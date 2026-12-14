from datetime import datetime

from typing import Literal

from pydantic import BaseModel, ConfigDict, Field

from app import config

USERNAME = Field(min_length=3, max_length=32, pattern=r"^[A-Za-z0-9_.-]+$")
EMAIL = Field(max_length=255, pattern=r"^[^@\s]+@[^@\s]+\.[^@\s]+$")
PASSWORD = Field(min_length=6, max_length=128)


class ORM(BaseModel):
    model_config = ConfigDict(from_attributes=True)


# ---------- Auth / spelers ----------
class RegisterIn(BaseModel):
    username: str = USERNAME
    email: str = EMAIL
    password: str = PASSWORD


class LoginIn(BaseModel):
    username: str  # gebruikersnaam of e-mail
    password: str


class PlayerUpdateIn(BaseModel):
    username: str | None = Field(default=None, min_length=3, max_length=32, pattern=r"^[A-Za-z0-9_.-]+$")
    email: str | None = Field(default=None, max_length=255, pattern=r"^[^@\s]+@[^@\s]+\.[^@\s]+$")
    password: str | None = Field(default=None, min_length=6, max_length=128)
    current_password: str | None = None  # verplicht bij wachtwoord wijzigen


class PlayerOut(ORM):
    id: int
    username: str
    email: str
    coins: int
    total_coins_collected: int
    selected_character: str
    is_admin: bool
    created_at: datetime


class PublicPlayerOut(BaseModel):
    id: int
    username: str
    best_score: int
    games_played: int
    created_at: datetime


class StatsOut(BaseModel):
    total_players: int
    total_games: int
    total_coins_collected: int
    highest_score: int


class TokenOut(BaseModel):
    access_token: str
    token_type: str = "bearer"
    expires_at: datetime
    player: PlayerOut


# ---------- Scores ----------
class ScoreOut(ORM):
    id: int
    score: int
    coins_collected: int
    golden_coins_collected: int
    duration_seconds: int | None
    level: int
    created_at: datetime


class LeaderboardEntry(BaseModel):
    rank: int
    player_id: int
    username: str
    best_score: int
    achieved_at: datetime


# ---------- Coins ----------
class CoinsOut(BaseModel):
    coins: int
    total_coins_collected: int


class CoinTransactionOut(ORM):
    id: int
    amount: int
    reason: str
    reference: str | None
    balance_after: int
    created_at: datetime


# ---------- Shop / upgrades ----------
class UpgradeOut(ORM):
    id: int
    code: str
    name: str
    description: str
    category: str
    effect: dict
    price: int
    consumable: bool
    max_quantity: int
    active: bool


class CharacterOut(BaseModel):
    code: str
    name: str
    description: str
    price: int
    owned: bool
    selected: bool


class CharacterSelectIn(BaseModel):
    code: str


class OwnedUpgradeOut(BaseModel):
    upgrade: UpgradeOut
    quantity: int
    purchased_at: datetime


class BuyIn(BaseModel):
    quantity: int = Field(default=1, ge=1, le=99)


class BuyOut(BaseModel):
    upgrade: UpgradeOut
    quantity_owned: int
    coins_spent: int
    coins_left: int


class DashboardOut(BaseModel):
    player: PlayerOut
    best_score: int
    games_played: int
    rank: int | None
    recent_scores: list[ScoreOut]
    upgrades: list[OwnedUpgradeOut]


# ---------- Game (Unreal) ----------
class GameStartIn(BaseModel):
    # codes van verbruikbare upgrades die je dit potje wilt inzetten (elk kost 1 uit je voorraad)
    use_upgrades: list[str] = Field(default_factory=list, max_length=20)


class GameStartOut(BaseModel):
    session_id: int
    game_token: str
    join_code: str  # 6 tekens, als de game niet via de link start kan de speler dit intypen
    launch_url: str  # coincollector://start?token=... -> opent de game (na registreren protocol)
    expires_at: datetime
    character: str
    loadout: list[str]


class GameJoinIn(BaseModel):
    code: str = Field(min_length=4, max_length=8)


class GameSessionOut(BaseModel):
    """Wat de game opvraagt bij het opstarten: wie speelt er, welk personage en welke add-ons."""

    session_id: int
    player_id: int
    username: str
    status: str
    character: str
    loadout: list[str]  # alleen de codes
    upgrades: list[UpgradeOut]  # volledige info incl. effect-waarden
    expires_at: datetime


class GameJoinOut(GameSessionOut):
    game_token: str


class GameStatusOut(BaseModel):
    """Voor de website: is het gestarte potje al klaar, en wat was de score?"""

    session_id: int
    status: str
    started_at: datetime
    finished_at: datetime | None
    score: ScoreOut | None


class GameResultIn(BaseModel):
    score: int = Field(ge=0, le=config.MAX_SCORE)
    coins_collected: int = Field(ge=0, le=config.MAX_COINS_PER_GAME)
    golden_coins_collected: int = Field(default=0, ge=0, le=config.MAX_COINS_PER_GAME)
    duration_seconds: int | None = Field(default=None, ge=0, le=3600)
    level: int = Field(default=1, ge=1, le=99)


class GameResultOut(BaseModel):
    score: ScoreOut
    coins_earned: int
    coins_balance: int
    new_highscore: bool


# ---------- Beheer (admin) ----------
Category = Literal["boost", "perk", "character"]


class UpgradeIn(BaseModel):
    code: str = Field(min_length=2, max_length=32, pattern=r"^[a-z0-9_]+$")
    name: str = Field(min_length=1, max_length=64)
    description: str = Field(default="", max_length=255)
    category: Category = "boost"
    effect: dict = Field(default_factory=dict)
    price: int = Field(ge=0, le=1_000_000)
    consumable: bool = True
    max_quantity: int = Field(default=99, ge=1, le=999)
    active: bool = True


class UpgradeUpdateIn(BaseModel):
    name: str | None = Field(default=None, min_length=1, max_length=64)
    description: str | None = Field(default=None, max_length=255)
    category: Category | None = None
    effect: dict | None = None
    price: int | None = Field(default=None, ge=0, le=1_000_000)
    consumable: bool | None = None
    max_quantity: int | None = Field(default=None, ge=1, le=999)
    active: bool | None = None


class AdminPlayerUpdateIn(BaseModel):
    is_admin: bool | None = None
    username: str | None = Field(default=None, min_length=3, max_length=32, pattern=r"^[A-Za-z0-9_.-]+$")
    email: str | None = Field(default=None, max_length=255, pattern=r"^[^@\s]+@[^@\s]+\.[^@\s]+$")


class CoinsAdjustIn(BaseModel):
    amount: int = Field(ge=-1_000_000, le=1_000_000, description="Positief = erbij, negatief = eraf")
    reason: str = Field(default="admin", max_length=32)


class GiveUpgradeIn(BaseModel):
    code: str
    quantity: int = Field(default=1, ge=1, le=99)


class AdminScoreIn(BaseModel):
    score: int = Field(ge=0, le=config.MAX_SCORE)
    coins_collected: int = Field(default=0, ge=0, le=config.MAX_COINS_PER_GAME)
    golden_coins_collected: int = Field(default=0, ge=0, le=config.MAX_COINS_PER_GAME)
    duration_seconds: int | None = Field(default=None, ge=0, le=3600)
    level: int = Field(default=1, ge=1, le=99)
    add_coins_to_balance: bool = False
