"""Gedeelde query's die door meerdere routers gebruikt worden."""
from fastapi import HTTPException, status
from sqlalchemy import delete, func, select, update
from sqlalchemy.exc import IntegrityError
from sqlalchemy.orm import Session

from app import config
from app.models import AuthToken, CoinTransaction, GameSession, Player, PlayerUpgrade, Score
from app.schemas import OwnedUpgradeOut, UpgradeOut


def update_username(db: Session, player: Player, username: str) -> None:
    """Wijzig de naam binnen de lopende transactie, met behoud van het spelers-ID."""
    if username == player.username:
        return
    name = username.lower()
    if name in config.ADMIN_USERNAMES and not player.is_admin:
        raise HTTPException(status.HTTP_409_CONFLICT, "Deze gebruikersnaam is gereserveerd")
    if db.scalar(select(Player.id).where(Player.id != player.id, func.lower(Player.username) == name)):
        raise HTTPException(status.HTTP_409_CONFLICT, "Gebruikersnaam is al in gebruik")
    player.username = username
    try:
        db.flush()
    except IntegrityError as exc:
        # Een andere speler kan de naam net na de controle hebben opgeslagen.
        db.rollback()
        raise HTTPException(status.HTTP_409_CONFLICT, "Gebruikersnaam is al in gebruik") from exc


def best_score(db: Session, player_id: int) -> int:
    return db.scalar(select(func.max(Score.score)).where(Score.player_id == player_id)) or 0


def games_played(db: Session, player_id: int) -> int:
    return db.scalar(select(func.count(Score.id)).where(Score.player_id == player_id)) or 0


def rank_of(db: Session, player_id: int) -> int | None:
    """Plek op de ranglijst (1 = beste), None als de speler nog niet gespeeld heeft."""
    mine = db.scalar(select(func.max(Score.score)).where(Score.player_id == player_id))
    if mine is None:
        return None
    best_per_player = select(func.max(Score.score).label("best")).group_by(Score.player_id).subquery()
    better = db.scalar(select(func.count()).select_from(best_per_player).where(best_per_player.c.best > mine)) or 0
    return better + 1


def owned_upgrades(db: Session, player: Player) -> list[OwnedUpgradeOut]:
    rows = db.scalars(
        select(PlayerUpgrade).where(PlayerUpgrade.player_id == player.id, PlayerUpgrade.quantity > 0)
    ).all()
    return [
        OwnedUpgradeOut(upgrade=UpgradeOut.model_validate(r.upgrade), quantity=r.quantity, purchased_at=r.purchased_at)
        for r in rows
    ]


def delete_score(db: Session, score: Score) -> None:
    """Score verwijderen (ook de verwijzing vanuit een game-sessie)."""
    db.execute(update(GameSession).where(GameSession.score_id == score.id).values(score_id=None))
    db.delete(score)


def delete_player(db: Session, player: Player) -> None:
    """Speler en al zijn gegevens verwijderen."""
    pid = player.id
    db.execute(delete(GameSession).where(GameSession.player_id == pid))
    db.execute(delete(CoinTransaction).where(CoinTransaction.player_id == pid))
    db.execute(delete(AuthToken).where(AuthToken.player_id == pid))
    db.execute(delete(PlayerUpgrade).where(PlayerUpgrade.player_id == pid))
    db.execute(delete(Score).where(Score.player_id == pid))
    db.expunge(player)
    db.execute(delete(Player).where(Player.id == pid))
