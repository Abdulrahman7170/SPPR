from datetime import datetime

from sqlalchemy import JSON, ForeignKey, String, UniqueConstraint
from sqlalchemy.orm import Mapped, mapped_column, relationship

from app.database import Base, utcnow


class Player(Base):
    """Spelersgegevens + coin-saldo."""

    __tablename__ = "players"

    id: Mapped[int] = mapped_column(primary_key=True)
    username: Mapped[str] = mapped_column(String(32), unique=True, index=True)
    email: Mapped[str] = mapped_column(String(255), unique=True, index=True)
    password_hash: Mapped[str] = mapped_column(String(255))
    coins: Mapped[int] = mapped_column(default=0)  # huidig saldo (te besteden)
    total_coins_collected: Mapped[int] = mapped_column(default=0)  # alles ooit verzameld
    selected_character: Mapped[str] = mapped_column(String(32), default="default")
    is_admin: Mapped[bool] = mapped_column(default=False)  # beheerder: mag shop/spelers/scores beheren
    created_at: Mapped[datetime] = mapped_column(default=utcnow)

    scores: Mapped[list["Score"]] = relationship(back_populates="player", cascade="all, delete-orphan")
    upgrades: Mapped[list["PlayerUpgrade"]] = relationship(back_populates="player", cascade="all, delete-orphan")


class AuthToken(Base):
    """Login-token (alleen de hash wordt opgeslagen)."""

    __tablename__ = "auth_tokens"

    id: Mapped[int] = mapped_column(primary_key=True)
    token_hash: Mapped[str] = mapped_column(String(64), unique=True, index=True)
    player_id: Mapped[int] = mapped_column(ForeignKey("players.id", ondelete="CASCADE"))
    created_at: Mapped[datetime] = mapped_column(default=utcnow)
    expires_at: Mapped[datetime]

    player: Mapped[Player] = relationship()


class Score(Base):
    """Eén gespeeld potje."""

    __tablename__ = "scores"

    id: Mapped[int] = mapped_column(primary_key=True)
    player_id: Mapped[int] = mapped_column(ForeignKey("players.id", ondelete="CASCADE"), index=True)
    score: Mapped[int] = mapped_column(index=True)
    coins_collected: Mapped[int] = mapped_column(default=0)
    golden_coins_collected: Mapped[int] = mapped_column(default=0)
    duration_seconds: Mapped[int | None] = mapped_column(default=None)
    level: Mapped[int] = mapped_column(default=1, index=True)
    created_at: Mapped[datetime] = mapped_column(default=utcnow)

    player: Mapped[Player] = relationship(back_populates="scores")


class CoinTransaction(Base):
    """Logboek van coins erbij (game) en eraf (shop)."""

    __tablename__ = "coin_transactions"

    id: Mapped[int] = mapped_column(primary_key=True)
    player_id: Mapped[int] = mapped_column(ForeignKey("players.id", ondelete="CASCADE"), index=True)
    amount: Mapped[int]  # positief = erbij, negatief = uitgegeven
    reason: Mapped[str] = mapped_column(String(32))  # "game" | "purchase"
    reference: Mapped[str | None] = mapped_column(String(64), default=None)
    balance_after: Mapped[int]
    created_at: Mapped[datetime] = mapped_column(default=utcnow)


class Upgrade(Base):
    """Iets dat in de coinshop te koop is (boost, power-up, skin ...)."""

    __tablename__ = "upgrades"

    id: Mapped[int] = mapped_column(primary_key=True)
    code: Mapped[str] = mapped_column(String(32), unique=True)  # sleutel die de game gebruikt
    name: Mapped[str] = mapped_column(String(64))
    description: Mapped[str] = mapped_column(String(255), default="")
    category: Mapped[str] = mapped_column(String(16), default="boost")  # boost | perk | character
    effect: Mapped[dict] = mapped_column(JSON, default=dict)  # waarden die de game gebruikt
    price: Mapped[int]
    consumable: Mapped[bool] = mapped_column(default=True)  # True = wordt per potje verbruikt
    max_quantity: Mapped[int] = mapped_column(default=99)
    active: Mapped[bool] = mapped_column(default=True)


class PlayerUpgrade(Base):
    """Gekochte upgrades van een speler (voorraad)."""

    __tablename__ = "player_upgrades"
    __table_args__ = (UniqueConstraint("player_id", "upgrade_id"),)

    id: Mapped[int] = mapped_column(primary_key=True)
    player_id: Mapped[int] = mapped_column(ForeignKey("players.id", ondelete="CASCADE"), index=True)
    upgrade_id: Mapped[int] = mapped_column(ForeignKey("upgrades.id", ondelete="CASCADE"))
    quantity: Mapped[int] = mapped_column(default=0)
    purchased_at: Mapped[datetime] = mapped_column(default=utcnow)

    player: Mapped[Player] = relationship(back_populates="upgrades")
    upgrade: Mapped[Upgrade] = relationship()


class GameSession(Base):
    """Een potje dat vanaf de website is gestart; de game gebruikt het game_token."""

    __tablename__ = "game_sessions"

    id: Mapped[int] = mapped_column(primary_key=True)
    player_id: Mapped[int] = mapped_column(ForeignKey("players.id", ondelete="CASCADE"), index=True)
    token_hash: Mapped[str] = mapped_column(String(64), unique=True, index=True)
    join_code: Mapped[str | None] = mapped_column(String(8), unique=True, default=None)  # in de game in te typen
    status: Mapped[str] = mapped_column(String(16), default="started")  # started | finished
    character: Mapped[str] = mapped_column(String(32), default="default")
    loadout: Mapped[list] = mapped_column(JSON, default=list)  # upgrade-codes voor dit potje
    started_at: Mapped[datetime] = mapped_column(default=utcnow)
    expires_at: Mapped[datetime]
    finished_at: Mapped[datetime | None] = mapped_column(default=None)
    score_id: Mapped[int | None] = mapped_column(ForeignKey("scores.id"), default=None)

    player: Mapped[Player] = relationship()
