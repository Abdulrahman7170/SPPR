from fastapi import APIRouter, Query
from sqlalchemy import func, select, true

from app.deps import DB
from app.models import Player, Score
from app.schemas import LeaderboardEntry

router = APIRouter(prefix="/scores", tags=["Scores"])


@router.get("/leaderboard", response_model=list[LeaderboardEntry])
def leaderboard(
    db: DB,
    limit: int = Query(10, ge=1, le=100),
    level: int | None = Query(None, ge=1, description="Alleen scores van dit level"),
):
    """Ranglijst: beste score per speler, hoogste eerst."""
    cond = Score.level == level if level else true()
    best = (
        select(Score.player_id, func.max(Score.score).label("best"))
        .where(cond)
        .group_by(Score.player_id)
        .subquery()
    )
    # vroegste moment waarop die beste score gehaald is
    achieved = (
        select(Score.player_id, func.min(Score.created_at).label("at"))
        .join(best, (best.c.player_id == Score.player_id) & (best.c.best == Score.score))
        .where(cond)
        .group_by(Score.player_id)
        .subquery()
    )
    rows = db.execute(
        select(Player.id, Player.username, best.c.best, achieved.c.at)
        .join(best, best.c.player_id == Player.id)
        .join(achieved, achieved.c.player_id == Player.id)
        .order_by(best.c.best.desc(), achieved.c.at.asc())
        .limit(limit)
    ).all()
    return [
        LeaderboardEntry(rank=i, player_id=pid, username=name, best_score=sc, achieved_at=at)
        for i, (pid, name, sc, at) in enumerate(rows, start=1)
    ]
