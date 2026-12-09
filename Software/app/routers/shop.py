from typing import Literal

from fastapi import APIRouter, HTTPException, status
from sqlalchemy import select

from app.deps import DB, CurrentPlayer
from app.models import CoinTransaction, PlayerUpgrade, Upgrade
from app.schemas import BuyIn, BuyOut, UpgradeOut

router = APIRouter(prefix="/shop", tags=["Coinshop"])


@router.get("/upgrades", response_model=list[UpgradeOut])
def list_upgrades(db: DB, category: Literal["boost", "perk", "character"] | None = None):
    """Alles wat in de coinshop te koop is. Filter optioneel op categorie."""
    q = select(Upgrade).where(Upgrade.active)
    if category:
        q = q.where(Upgrade.category == category)
    return db.scalars(q.order_by(Upgrade.price)).all()


@router.post("/upgrades/{code}/buy", response_model=BuyOut)
def buy_upgrade(code: str, data: BuyIn, player: CurrentPlayer, db: DB):
    """Upgrade kopen met coins."""
    upgrade = db.scalar(select(Upgrade).where(Upgrade.code == code, Upgrade.active))
    if upgrade is None:
        raise HTTPException(status.HTTP_404_NOT_FOUND, "Upgrade bestaat niet")

    owned = db.scalar(
        select(PlayerUpgrade).where(PlayerUpgrade.player_id == player.id, PlayerUpgrade.upgrade_id == upgrade.id)
    )
    have = owned.quantity if owned else 0
    if have + data.quantity > upgrade.max_quantity:
        raise HTTPException(status.HTTP_409_CONFLICT, f"Je mag maximaal {upgrade.max_quantity} hebben")

    cost = upgrade.price * data.quantity
    if player.coins < cost:
        raise HTTPException(status.HTTP_402_PAYMENT_REQUIRED, f"Niet genoeg coins (nodig: {cost}, je hebt {player.coins})")

    player.coins -= cost
    if owned is None:
        owned = PlayerUpgrade(player_id=player.id, upgrade_id=upgrade.id, quantity=0)
        db.add(owned)
    owned.quantity = have + data.quantity
    db.add(CoinTransaction(player_id=player.id, amount=-cost, reason="purchase", reference=upgrade.code, balance_after=player.coins))
    db.commit()
    return BuyOut(
        upgrade=UpgradeOut.model_validate(upgrade), quantity_owned=owned.quantity, coins_spent=cost, coins_left=player.coins
    )
