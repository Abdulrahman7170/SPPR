from fastapi import APIRouter, HTTPException, Query, status
from sqlalchemy import func, select

from app.deps import DB, CurrentPlayer
from app.models import CoinTransaction, Player, PlayerUpgrade, Score, Upgrade
from app.schemas import (
    CharacterOut,
    CharacterSelectIn,
    CoinsOut,
    CoinTransactionOut,
    DashboardOut,
    OwnedUpgradeOut,
    PlayerOut,
    PlayerUpdateIn,
    PublicPlayerOut,
    ScoreOut,
)
from app.security import hash_password, verify_password
from app.seed import DEFAULT_CHARACTER
from app.services import best_score, games_played, owned_upgrades, rank_of

router = APIRouter(prefix="/players", tags=["Spelers"])


@router.get("/me", response_model=PlayerOut)
def get_me(player: CurrentPlayer):
    """Spelersgegevens van de ingelogde speler (My account)."""
    return player


@router.patch("/me", response_model=PlayerOut)
def update_me(data: PlayerUpdateIn, player: CurrentPlayer, db: DB):
    """E-mail en/of wachtwoord wijzigen."""
    if data.email is not None and data.email.lower() != player.email:
        if db.scalar(select(Player).where(func.lower(Player.email) == data.email.lower())):
            raise HTTPException(status.HTTP_409_CONFLICT, "E-mail is al in gebruik")
        player.email = data.email.lower()
    if data.password is not None:
        if not data.current_password or not verify_password(data.current_password, player.password_hash):
            raise HTTPException(status.HTTP_400_BAD_REQUEST, "Huidig wachtwoord klopt niet")
        player.password_hash = hash_password(data.password)
    db.commit()
    return player


@router.get("/me/dashboard", response_model=DashboardOut)
def dashboard(player: CurrentPlayer, db: DB):
    """Alles voor de dashboardpagina in één request."""
    recent = db.scalars(
        select(Score).where(Score.player_id == player.id).order_by(Score.created_at.desc(), Score.id.desc()).limit(5)
    ).all()
    return DashboardOut(
        player=PlayerOut.model_validate(player),
        best_score=best_score(db, player.id),
        games_played=games_played(db, player.id),
        rank=rank_of(db, player.id),
        recent_scores=[ScoreOut.model_validate(s) for s in recent],
        upgrades=owned_upgrades(db, player),
    )


@router.get("/me/scores", response_model=list[ScoreOut])
def my_scores(
    player: CurrentPlayer,
    db: DB,
    limit: int = Query(20, ge=1, le=100),
    offset: int = Query(0, ge=0),
):
    """Eerdere scores van de ingelogde speler, nieuwste eerst."""
    return db.scalars(
        select(Score)
        .where(Score.player_id == player.id)
        .order_by(Score.created_at.desc(), Score.id.desc())
        .limit(limit)
        .offset(offset)
    ).all()


@router.get("/me/coins", response_model=CoinsOut)
def my_coins(player: CurrentPlayer):
    """Huidig coin-saldo en totaal ooit verzameld."""
    return CoinsOut(coins=player.coins, total_coins_collected=player.total_coins_collected)


@router.get("/me/coins/history", response_model=list[CoinTransactionOut])
def my_coin_history(player: CurrentPlayer, db: DB, limit: int = Query(50, ge=1, le=200)):
    """Wanneer zijn er coins bijgekomen (game) of uitgegeven (shop)."""
    return db.scalars(
        select(CoinTransaction)
        .where(CoinTransaction.player_id == player.id)
        .order_by(CoinTransaction.id.desc())
        .limit(limit)
    ).all()


@router.get("/me/upgrades", response_model=list[OwnedUpgradeOut])
def my_upgrades(player: CurrentPlayer, db: DB):
    """Gekochte upgrades (My upgrades)."""
    return owned_upgrades(db, player)


def _owned_codes(db: DB, player: Player) -> set[str]:
    return set(db.scalars(
        select(Upgrade.code).join(PlayerUpgrade, PlayerUpgrade.upgrade_id == Upgrade.id)
        .where(PlayerUpgrade.player_id == player.id, PlayerUpgrade.quantity > 0)
    ))


@router.get("/me/characters", response_model=list[CharacterOut])
def my_characters(player: CurrentPlayer, db: DB):
    """Alle personages, met of je ze hebt en welke gekozen is (personage kiezen)."""
    owned = _owned_codes(db, player) | {DEFAULT_CHARACTER}
    chars = [CharacterOut(code=DEFAULT_CHARACTER, name="Standaard", description="Het standaard personage.",
                          price=0, owned=True, selected=player.selected_character == DEFAULT_CHARACTER)]
    for u in db.scalars(select(Upgrade).where(Upgrade.category == "character", Upgrade.active).order_by(Upgrade.price)):
        chars.append(CharacterOut(code=u.code, name=u.name, description=u.description, price=u.price,
                                  owned=u.code in owned, selected=player.selected_character == u.code))
    return chars


@router.put("/me/character", response_model=PlayerOut)
def select_character(data: CharacterSelectIn, player: CurrentPlayer, db: DB):
    """Personage kiezen. Moet 'default' zijn of een gekocht personage."""
    if data.code != DEFAULT_CHARACTER:
        u = db.scalar(select(Upgrade).where(Upgrade.code == data.code, Upgrade.category == "character"))
        if u is None:
            raise HTTPException(status.HTTP_404_NOT_FOUND, "Personage bestaat niet")
        if data.code not in _owned_codes(db, player):
            raise HTTPException(status.HTTP_403_FORBIDDEN, "Dit personage heb je nog niet gekocht")
    player.selected_character = data.code
    db.commit()
    return player


@router.get("/{player_id}", response_model=PublicPlayerOut)
def get_player(player_id: int, db: DB):
    """Openbaar profiel van een speler."""
    p = db.get(Player, player_id)
    if p is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Speler niet gevonden")
    return PublicPlayerOut(
        id=p.id, username=p.username, best_score=best_score(db, p.id),
        games_played=games_played(db, p.id), created_at=p.created_at,
    )


@router.get("/{player_id}/scores", response_model=list[ScoreOut])
def player_scores(player_id: int, db: DB, limit: int = Query(20, ge=1, le=100)):
    """Scores van een andere speler."""
    if db.get(Player, player_id) is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Speler niet gevonden")
    return db.scalars(
        select(Score).where(Score.player_id == player_id).order_by(Score.created_at.desc(), Score.id.desc()).limit(limit)
    ).all()
