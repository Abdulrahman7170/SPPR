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
from datetime import timedelta
from urllib.parse import quote

from fastapi import APIRouter, HTTPException, status
from sqlalchemy import func, select

from app import config
from app.database import utcnow
from app.deps import DB, CurrentGameSession, CurrentPlayer
from app.models import CoinTransaction, GameSession, PlayerUpgrade, Score, Upgrade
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
    return dict(
        session_id=gs.id, player_id=gs.player_id, username=gs.player.username, status=gs.status,
        character=gs.character, loadout=gs.loadout,
        upgrades=[UpgradeOut.model_validate(u) for u in ups], expires_at=gs.expires_at,
    )


@router.post("/sessions", response_model=GameStartOut, status_code=status.HTTP_201_CREATED)
def start_game(data: GameStartIn, player: CurrentPlayer, db: DB):
    """Nieuw potje starten (vanaf de website, of vanuit de game na inloggen).
    Gekozen boosts/perks gaan 1 omlaag in voorraad. Het gekozen personage gaat automatisch mee."""
    owned = {
        pu.upgrade.code: pu
        for pu in db.scalars(select(PlayerUpgrade).where(PlayerUpgrade.player_id == player.id, PlayerUpgrade.quantity > 0))
    }
    loadout: list[str] = []
    for code in dict.fromkeys(data.use_upgrades):  # dubbele codes negeren
        pu = owned.get(code)
        if pu is None:
            raise HTTPException(status.HTTP_409_CONFLICT, f"Je hebt geen '{code}'")
        if not pu.upgrade.consumable:
            continue  # personages gaan via `character`
        pu.quantity -= 1
        loadout.append(code)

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
    gs = db.scalar(select(GameSession).where(GameSession.join_code == data.code.strip().upper()))
    if gs is None or gs.status != "started" or gs.expires_at < utcnow():
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Code onbekend of verlopen")
    token = new_token()
    gs.token_hash = hash_token(token)  # nieuw token; eventueel oud token vervalt
    gs.join_code = None
    db.commit()
    return GameJoinOut(**_session_out(db, gs), game_token=token)


@router.get("/session", response_model=GameSessionOut)
def get_session(gs: CurrentGameSession, db: DB):
    """Voor de game: wie speelt er, met welk personage en welke add-ons (incl. effect-waarden)."""
    return _session_out(db, gs)


@router.post("/session/finish", response_model=GameResultOut)
def finish_session(data: GameResultIn, gs: CurrentGameSession, db: DB):
    """Voor de game: eindscore insturen. Kan maar één keer per sessie."""
    if gs.status != "started":
        raise HTTPException(status.HTTP_409_CONFLICT, "Deze sessie is al afgerond")
    if gs.expires_at < utcnow():
        raise HTTPException(status.HTTP_410_GONE, "Sessie is verlopen")
    if data.golden_coins_collected > data.coins_collected:
        raise HTTPException(status.HTTP_422_UNPROCESSABLE_CONTENT, "golden_coins_collected kan niet hoger zijn dan coins_collected")

    player = gs.player
    previous_best = db.scalar(select(func.max(Score.score)).where(Score.player_id == player.id))

    score = Score(
        player_id=player.id,
        score=data.score,
        coins_collected=data.coins_collected,
        golden_coins_collected=data.golden_coins_collected,
        duration_seconds=data.duration_seconds,
        level=data.level,
    )
    db.add(score)
    player.coins += data.coins_collected
    player.total_coins_collected += data.coins_collected
    db.flush()
    if data.coins_collected:
        db.add(CoinTransaction(
            player_id=player.id, amount=data.coins_collected, reason="game",
            reference=f"session:{gs.id}", balance_after=player.coins,
        ))
    gs.status = "finished"
    gs.finished_at = utcnow()
    gs.score_id = score.id
    gs.join_code = None
    db.commit()

    return GameResultOut(
        score=ScoreOut.model_validate(score),
        coins_earned=data.coins_collected,
        coins_balance=player.coins,
        new_highscore=previous_best is None or data.score > previous_best,
    )
