"""Beheer (admin): dingen toevoegen, aanpassen en verwijderen.

Alleen voor spelers met is_admin = true. Iemand admin maken:
    Maak-Admin.cmd <gebruikersnaam>
"""
from fastapi import APIRouter, HTTPException, Query, status
from sqlalchemy import delete, func, select, update

from app.database import utcnow
from app.deps import DB, AdminPlayer
from app.models import CoinTransaction, Player, PlayerUpgrade, Score, Upgrade
from app.schemas import (
    AdminPlayerUpdateIn,
    AdminScoreIn,
    CoinsAdjustIn,
    GiveUpgradeIn,
    OwnedUpgradeOut,
    PlayerOut,
    ScoreOut,
    UpgradeIn,
    UpgradeOut,
    UpgradeUpdateIn,
)
from app.seed import DEFAULT_CHARACTER
from app.services import delete_player, delete_score, owned_upgrades

router = APIRouter(prefix="/admin", tags=["Beheer (admin)"])


def _player_or_404(db: DB, player_id: int) -> Player:
    p = db.get(Player, player_id)
    if p is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Speler niet gevonden")
    return p


def _upgrade_or_404(db: DB, code: str) -> Upgrade:
    u = db.scalar(select(Upgrade).where(Upgrade.code == code))
    if u is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Upgrade niet gevonden")
    return u


# ---------------- Shop-items ----------------
@router.get("/upgrades", response_model=list[UpgradeOut])
def all_upgrades(_: AdminPlayer, db: DB):
    """Alle shop-items, ook die uit de shop zijn gehaald (active = false)."""
    return db.scalars(select(Upgrade).order_by(Upgrade.category, Upgrade.price)).all()


@router.post("/upgrades", response_model=UpgradeOut, status_code=status.HTTP_201_CREATED)
def create_upgrade(data: UpgradeIn, _: AdminPlayer, db: DB):
    """Nieuw item toevoegen aan de coinshop."""
    if db.scalar(select(Upgrade).where(Upgrade.code == data.code)):
        raise HTTPException(status.HTTP_409_CONFLICT, f"Code '{data.code}' bestaat al")
    u = Upgrade(**data.model_dump())
    db.add(u)
    db.commit()
    return u


@router.patch("/upgrades/{code}", response_model=UpgradeOut)
def update_upgrade(code: str, data: UpgradeUpdateIn, _: AdminPlayer, db: DB):
    """Item aanpassen (alleen de velden die je meestuurt). Met {"active": true} zet je een item terug in de shop."""
    u = _upgrade_or_404(db, code)
    for field, value in data.model_dump(exclude_unset=True).items():
        if value is not None:
            setattr(u, field, value)
    db.commit()
    return u


@router.delete("/upgrades/{code}", status_code=status.HTTP_204_NO_CONTENT)
def delete_upgrade(
    code: str,
    _: AdminPlayer,
    db: DB,
    permanent: bool = Query(False, description="true = helemaal verwijderen, ook uit de voorraad van spelers"),
):
    """Item uit de shop halen. Standaard blijft het bestaan (active = false) en houden spelers het.
    Met ?permanent=true wordt het ook bij alle spelers verwijderd."""
    u = _upgrade_or_404(db, code)
    if not permanent:
        u.active = False
    else:
        db.execute(delete(PlayerUpgrade).where(PlayerUpgrade.upgrade_id == u.id))
        db.execute(update(Player).where(Player.selected_character == code).values(selected_character=DEFAULT_CHARACTER))
        db.delete(u)
    db.commit()


# ---------------- Spelers ----------------
@router.get("/players", response_model=list[PlayerOut])
def all_players(_: AdminPlayer, db: DB):
    """Alle spelers met e-mail, coins en admin-status."""
    return db.scalars(select(Player).order_by(Player.id)).all()


@router.patch("/players/{player_id}", response_model=PlayerOut)
def update_player(player_id: int, data: AdminPlayerUpdateIn, _: AdminPlayer, db: DB):
    """Gebruikersnaam, e-mail of admin-status van een speler aanpassen."""
    p = _player_or_404(db, player_id)
    if data.username and data.username.lower() != p.username.lower():
        if db.scalar(select(Player).where(func.lower(Player.username) == data.username.lower())):
            raise HTTPException(status.HTTP_409_CONFLICT, "Gebruikersnaam is al in gebruik")
        p.username = data.username
    if data.email and data.email.lower() != p.email:
        if db.scalar(select(Player).where(func.lower(Player.email) == data.email.lower())):
            raise HTTPException(status.HTTP_409_CONFLICT, "E-mail is al in gebruik")
        p.email = data.email.lower()
    if data.is_admin is not None:
        p.is_admin = data.is_admin
    db.commit()
    return p


@router.delete("/players/{player_id}", status_code=status.HTTP_204_NO_CONTENT)
def remove_player(player_id: int, admin: AdminPlayer, db: DB):
    """Speler verwijderen, met al zijn scores, coins en upgrades."""
    p = _player_or_404(db, player_id)
    if p.id == admin.id:
        raise HTTPException(status.HTTP_409_CONFLICT, "Je kunt jezelf hier niet verwijderen (gebruik DELETE /players/me)")
    delete_player(db, p)
    db.commit()


@router.post("/players/{player_id}/coins", response_model=PlayerOut)
def adjust_coins(player_id: int, data: CoinsAdjustIn, _: AdminPlayer, db: DB):
    """Coins geven (positief) of afpakken (negatief)."""
    p = _player_or_404(db, player_id)
    if p.coins + data.amount < 0:
        raise HTTPException(status.HTTP_409_CONFLICT, f"Saldo kan niet onder 0 (speler heeft {p.coins})")
    p.coins += data.amount
    db.add(CoinTransaction(player_id=p.id, amount=data.amount, reason=data.reason, reference="admin", balance_after=p.coins))
    db.commit()
    return p


@router.get("/players/{player_id}/upgrades", response_model=list[OwnedUpgradeOut])
def player_upgrades(player_id: int, _: AdminPlayer, db: DB):
    """Voorraad van een speler bekijken."""
    return owned_upgrades(db, _player_or_404(db, player_id))


@router.post("/players/{player_id}/upgrades", response_model=list[OwnedUpgradeOut])
def give_upgrade(player_id: int, data: GiveUpgradeIn, _: AdminPlayer, db: DB):
    """Een speler gratis een upgrade geven."""
    p = _player_or_404(db, player_id)
    u = _upgrade_or_404(db, data.code)
    owned = db.scalar(select(PlayerUpgrade).where(PlayerUpgrade.player_id == p.id, PlayerUpgrade.upgrade_id == u.id))
    if owned is None:
        owned = PlayerUpgrade(player_id=p.id, upgrade_id=u.id, quantity=0, purchased_at=utcnow())
        db.add(owned)
    owned.quantity = min(u.max_quantity, owned.quantity + data.quantity)
    db.commit()
    return owned_upgrades(db, p)


@router.delete("/players/{player_id}/upgrades/{code}", status_code=status.HTTP_204_NO_CONTENT)
def take_upgrade(player_id: int, code: str, _: AdminPlayer, db: DB):
    """Een upgrade bij een speler weghalen."""
    p = _player_or_404(db, player_id)
    u = _upgrade_or_404(db, code)
    db.execute(delete(PlayerUpgrade).where(PlayerUpgrade.player_id == p.id, PlayerUpgrade.upgrade_id == u.id))
    if p.selected_character == code:
        p.selected_character = DEFAULT_CHARACTER
    db.commit()


# ---------------- Scores ----------------
@router.post("/players/{player_id}/scores", response_model=ScoreOut, status_code=status.HTTP_201_CREATED)
def add_score(player_id: int, data: AdminScoreIn, _: AdminPlayer, db: DB):
    """Handmatig een score toevoegen (bv. om te testen zonder game)."""
    p = _player_or_404(db, player_id)
    values = data.model_dump(exclude={"add_coins_to_balance"})
    if values["golden_coins_collected"] > values["coins_collected"]:
        raise HTTPException(status.HTTP_422_UNPROCESSABLE_CONTENT, "golden_coins_collected kan niet hoger zijn dan coins_collected")
    s = Score(player_id=p.id, **values)
    db.add(s)
    if data.add_coins_to_balance and data.coins_collected:
        p.coins += data.coins_collected
        p.total_coins_collected += data.coins_collected
        db.add(CoinTransaction(player_id=p.id, amount=data.coins_collected, reason="game", reference="admin", balance_after=p.coins))
    db.commit()
    return s


@router.delete("/scores/{score_id}", status_code=status.HTTP_204_NO_CONTENT)
def remove_score(score_id: int, _: AdminPlayer, db: DB):
    """Een score verwijderen (verdwijnt ook van de ranglijst)."""
    s = db.get(Score, score_id)
    if s is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Score niet gevonden")
    delete_score(db, s)
    db.commit()
