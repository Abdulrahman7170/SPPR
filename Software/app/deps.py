from typing import Annotated

from fastapi import Depends, Header, HTTPException, status
from fastapi.security import HTTPAuthorizationCredentials, HTTPBearer
from sqlalchemy import select
from sqlalchemy.orm import Session

from app import config
from app.database import get_db, utcnow
from app.models import AuthToken, GameSession, Player
from app.security import hash_token

DB = Annotated[Session, Depends(get_db)]


def apply_admin_list(db: Session, player: Player) -> None:
    """Maakt een speler admin als zijn naam in ADMIN_USERNAMES staat."""
    if not player.is_admin and player.username.lower() in config.ADMIN_USERNAMES:
        player.is_admin = True
        db.commit()
_bearer = HTTPBearer(auto_error=False)


def get_current_player(
    db: DB, creds: Annotated[HTTPAuthorizationCredentials | None, Depends(_bearer)]
) -> Player:
    if creds is None:
        raise HTTPException(status.HTTP_401_UNAUTHORIZED, "Niet ingelogd", headers={"WWW-Authenticate": "Bearer"})
    tok = db.scalar(select(AuthToken).where(AuthToken.token_hash == hash_token(creds.credentials)))
    if tok is None or tok.expires_at < utcnow():
        raise HTTPException(status.HTTP_401_UNAUTHORIZED, "Token ongeldig of verlopen", headers={"WWW-Authenticate": "Bearer"})
    apply_admin_list(db, tok.player)
    return tok.player


CurrentPlayer = Annotated[Player, Depends(get_current_player)]


def get_admin(player: CurrentPlayer) -> Player:
    if not player.is_admin:
        raise HTTPException(status.HTTP_403_FORBIDDEN, "Alleen voor beheerders (admin)")
    return player


AdminPlayer = Annotated[Player, Depends(get_admin)]


def get_game_session(db: DB, x_game_token: Annotated[str, Header()]) -> GameSession:
    gs = db.scalar(select(GameSession).where(GameSession.token_hash == hash_token(x_game_token)))
    if gs is None:
        raise HTTPException(status.HTTP_401_UNAUTHORIZED, "Onbekend game-token")
    return gs


CurrentGameSession = Annotated[GameSession, Depends(get_game_session)]
