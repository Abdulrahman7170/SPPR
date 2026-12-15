"""Koppeling met de Unreal-game.

Flow (zie docs/KOPPELING.md):
1. Website (ingelogd) -> POST /game/sessions               => game_token, join_code, launch_url
2. Website opent launch_url (coincollector://start?token=...) => Windows start de game met het token
   of: speler typt join_code in de game -> game doet POST /game/join => game_token
3. Game -> GET  /game/session        (header X-Game-Token)  => speler, personage, add-ons + effecten
4. Game -> POST /game/session/finish (header X-Game-Token)  => score + coins opgeslagen
5. Website -> GET /game/sessions/{id}                       => ziet dat het potje klaar is + score
"""
import secrets
from datetime import datetime, timedelta
from urllib.parse import quote

from fastapi import APIRouter, HTTPException, status
from sqlalchemy import func, select, update

from app import config
from app.database import utcnow
from app.deps import DB, CurrentGameSession, CurrentPlayer
from app.models import (
    CoinTransaction,
    GameSession,
    Player,
    PlayerUpgrade,
    Score,
    Upgrade,
)
from app.schemas import (
    GameJoinIn,
    GameJoinOut,
    GameResultIn,
    GameResultOut,
    GameSessionOut,
    GameStartIn,
    GameStartOut,
    GameStatusOut,
    ScoreOut,
    UpgradeOut,
)
from app.security import hash_token, new_token

router = APIRouter(prefix="/game", tags=["Game (Unreal)"])

_CODE_ALPHABET = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"  # zonder 0/O en 1/I


def _new_join_code(db: DB) -> str:
    while True:
        code = "".join(secrets.choice(_CODE_ALPHABET) for _ in range(6))
        if not db.scalar(select(GameSession.id).where(GameSession.join_code == code)):
            return code


def _session_out(db: DB, gs: GameSession) -> dict:
    ups = db.scalars(select(Upgrade).where(Upgrade.code.in_(gs.loadout))).all() if gs.loadout else []
    return {
        "session_id": gs.id,
        "player_id": gs.player_id,
        "username": gs.player.username,
        "status": gs.status,
        "character": gs.character,
        "loadout": gs.loadout,
        "upgrades": [UpgradeOut.model_validate(u) for u in ups],
        "expires_at": gs.expires_at,
    }


@router.post("/sessions", response_model=GameStartOut, status_code=status.HTTP_201_CREATED)
def start_game(data: GameStartIn, player: CurrentPlayer, db: DB):
    """Nieuw potje starten (vanaf de website, of vanuit de game na inloggen).
    Gekozen boosts/perks gaan 1 omlaag in voorraad. Het gekozen personage gaat automatisch mee."""
    selected = select(Upgrade).join(PlayerUpgrade).where(
        PlayerUpgrade.player_id == player.id,
        PlayerUpgrade.quantity > 0,
        Upgrade.code.in_(data.use_upgrades),
    )
    owned = {u.code: u for u in db.scalars(selected)} if data.use_upgrades else {}
    loadout: list[str] = []
    for code in dict.fromkeys(data.use_upgrades):  # dubbele codes negeren
        upgrade = owned.get(code)
        if upgrade is None:
            raise HTTPException(status.HTTP_409_CONFLICT, f"Je hebt geen '{code}'")
        if not upgrade.consumable:
            continue  # personages gaan via `character`
        loadout.append(code)

    # Verbruik elke boost maar één keer. De vaste volgorde voorkomt dat twee starts
    # met dezelfde boosts in verschillende volgorde op elkaar blijven wachten.
    for code in sorted(loadout):
        used = db.scalar(
            update(PlayerUpgrade)
            .where(
                PlayerUpgrade.player_id == player.id,
                PlayerUpgrade.upgrade_id == owned[code].id,
                PlayerUpgrade.quantity > 0,
            )
            .values(quantity=PlayerUpgrade.quantity - 1)
            .returning(PlayerUpgrade.id)
        )
        if used is None:
            raise HTTPException(status.HTTP_409_CONFLICT, f"Je hebt geen '{code}'")

    token = new_token()
    gs = GameSession(
        player_id=player.id,
        token_hash=hash_token(token),
        join_code=_new_join_code(db),
        character=player.selected_character,
        loadout=loadout,
        expires_at=utcnow() + timedelta(minutes=config.GAME_SESSION_MINUTES),
    )
    db.add(gs)
    db.commit()
    return GameStartOut(
        session_id=gs.id, game_token=token, join_code=gs.join_code,
        launch_url=f"{config.GAME_PROTOCOL}://start?token={quote(token)}",
        expires_at=gs.expires_at, character=gs.character, loadout=loadout,
    )


@router.get("/sessions/{session_id}", response_model=GameStatusOut)
def session_status(session_id: int, player: CurrentPlayer, db: DB):
    """Voor de website: status van een gestart potje (poll dit na het starten)."""
    gs = db.get(GameSession, session_id)
    if gs is None or gs.player_id != player.id:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Sessie niet gevonden")
    score = db.get(Score, gs.score_id) if gs.score_id else None
    return GameStatusOut(
        session_id=gs.id, status=gs.status, started_at=gs.started_at, finished_at=gs.finished_at,
        score=ScoreOut.model_validate(score) if score else None,
    )


@router.post("/join", response_model=GameJoinOut)
def join_with_code(data: GameJoinIn, db: DB):
    """Voor de game: code van de website intypen => game_token. Een code werkt één keer."""
    token = new_token()
    # Controleren en innemen in één opdracht, ook bij twee gelijktijdige aanmeldingen.
    gs = db.scalar(
        update(GameSession)
        .where(
            GameSession.join_code == data.code.strip().upper(),
            GameSession.status == "started",
            GameSession.expires_at > utcnow(),
        )
        .values(token_hash=hash_token(token), join_code=None)
        .returning(GameSession)
    )
    if gs is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Code onbekend of verlopen")
    result = GameJoinOut(**_session_out(db, gs), game_token=token)
    db.commit()
    return result


def _check_active(gs: GameSession, now: datetime) -> None:
    if gs.status != "started":
        raise HTTPException(status.HTTP_409_CONFLICT, "Deze sessie is al afgerond")
    if gs.expires_at <= now:
        raise HTTPException(status.HTTP_410_GONE, "Sessie is verlopen")


@router.get("/session", response_model=GameSessionOut)
def get_session(gs: CurrentGameSession, db: DB):
    """Voor de game: wie speelt er, met welk personage en welke add-ons (incl. effect-waarden)."""
    _check_active(gs, utcnow())
    return _session_out(db, gs)


@router.post("/session/finish", response_model=GameResultOut)
def finish_session(data: GameResultIn, gs: CurrentGameSession, db: DB):
    """Voor de game: eindscore insturen. Kan maar één keer per sessie."""
    finished_at = utcnow()
    _check_active(gs, finished_at)
    if data.golden_coins_collected > data.coins_collected:
        raise HTTPException(status.HTTP_422_UNPROCESSABLE_CONTENT, "golden_coins_collected kan niet hoger zijn dan coins_collected")

    # Sinds de tokencontrole kan een andere client de code of de score hebben ingestuurd.
    # Alleen de winnaar van deze update mag de score en het saldo in dezelfde transactie opslaan.
    claimed = db.scalar(
        update(GameSession)
        .where(
            GameSession.id == gs.id,
            GameSession.token_hash == gs.token_hash,
            GameSession.status == "started",
            GameSession.expires_at > finished_at,
        )
        .values(status="finished", finished_at=finished_at, join_code=None)
        .returning(GameSession.id)
    )
    if claimed is None:
        if db.scalar(select(GameSession.token_hash).where(GameSession.id == gs.id)) != gs.token_hash:
            raise HTTPException(status.HTTP_401_UNAUTHORIZED, "Onbekend game-token")
        raise HTTPException(status.HTTP_409_CONFLICT, "Deze sessie is al afgerond")

    # Ook twee verschillende potjes van dezelfde speler mogen geen coins overschrijven.
    balance = db.scalar(
        update(Player)
        .where(Player.id == gs.player_id)
        .values(
            coins=Player.coins + data.coins_collected,
            total_coins_collected=Player.total_coins_collected + data.coins_collected,
        )
        .returning(Player.coins)
    )
    if balance is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Speler niet gevonden")
    previous_best = db.scalar(select(func.max(Score.score)).where(Score.player_id == gs.player_id))

    score = Score(
        player_id=gs.player_id,
        score=data.score,
        coins_collected=data.coins_collected,
        golden_coins_collected=data.golden_coins_collected,
        duration_seconds=data.duration_seconds,
        level=data.level,
    )
    db.add(score)
    db.flush()
    if data.coins_collected:
        db.add(CoinTransaction(
            player_id=gs.player_id, amount=data.coins_collected, reason="game",
            reference=f"session:{gs.id}", balance_after=balance,
        ))
    gs.score_id = score.id
    db.commit()

    return GameResultOut(
        score=ScoreOut.model_validate(score),
        coins_earned=data.coins_collected,
        coins_balance=balance,
        new_highscore=previous_best is None or data.score > previous_best,
    )
