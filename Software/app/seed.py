"""Standaard-items voor de coinshop. Pas prijzen/teksten/effecten gerust aan.

category:
  boost     - verbruikbaar, 1 per potje (Trello: "Boost en powerups")
  perk      - goedkope tijdelijke boost, verbruikbaar (Trello: "Perks")
  character - permanent personage (Trello: "De speler kan een ander personage kiezen")

effect: vrije sleutels die de Unreal-game uitleest. Spreek met Jarno af wat ze precies betekenen.
"""
from sqlalchemy import select
from sqlalchemy.orm import Session

from app.models import Upgrade

DEFAULT_CHARACTER = "default"  # gratis, iedereen heeft dit personage

DEFAULT_UPGRADES = [
    dict(code="magnet", name="Muntmagneet", description="Trekt munten in de buurt naar je toe.",
         category="boost", price=50, effect={"radius": 500, "duration_seconds": 15}),
    dict(code="extra_time", name="Extra tijd", description="+10 seconden op de timer.",
         category="boost", price=75, effect={"extra_seconds": 10}),
    dict(code="double_coins", name="Dubbele munten", description="Elke munt telt dubbel.",
         category="boost", price=100, effect={"coin_multiplier": 2, "duration_seconds": 20}),
    dict(code="speed_boost", name="Snelheidsboost", description="Loop sneller.",
         category="boost", price=40, effect={"speed_multiplier": 1.5, "duration_seconds": 15}),
    dict(code="mini_boost", name="Mini-boost", description="Goedkope korte snelheidsboost.",
         category="perk", price=15, effect={"speed_multiplier": 1.25, "duration_seconds": 5}),
    dict(code="golden_skin", name="Gouden personage", description="Permanente gouden skin.",
         category="character", price=250, consumable=False, max_quantity=1, effect={}),
    dict(code="robot", name="Robot", description="Speel als robot.",
         category="character", price=150, consumable=False, max_quantity=1, effect={}),
]


def seed_upgrades(db: Session) -> None:
    """Voegt ontbrekende items toe en werkt categorie/effect van bestaande items bij.
    Prijzen die je in de database hebt aangepast blijven staan."""
    existing = {u.code: u for u in db.scalars(select(Upgrade))}
    for data in DEFAULT_UPGRADES:
        u = existing.get(data["code"])
        if u is None:
            db.add(Upgrade(**data))
        else:
            u.category = data["category"]
            u.effect = data["effect"]
    db.commit()
