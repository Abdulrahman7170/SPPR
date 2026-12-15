from datetime import timedelta

from fastapi import APIRouter, Depends, HTTPException, status
from fastapi.security import HTTPAuthorizationCredentials, HTTPBearer
from sqlalchemy import delete, func, or_, select

from app import config
from app.database import utcnow
from app.deps import DB, CurrentPlayer, apply_admin_list
from app.models import AuthToken, Player
from app.schemas import LoginIn, PlayerOut, RegisterIn, TokenOut
from app.security import hash_password, hash_token, new_token, verify_password

router = APIRouter(prefix="/auth", tags=["Account"])


def _issue_token(db: DB, player: Player) -> TokenOut:
    token = new_token()
    expires = utcnow() + timedelta(hours=config.ACCESS_TOKEN_HOURS)
    db.add(AuthToken(token_hash=hash_token(token), player_id=player.id, expires_at=expires))
    db.commit()
    return TokenOut(access_token=token, expires_at=expires, player=PlayerOut.model_validate(player))


@router.post("/register", response_model=TokenOut, status_code=status.HTTP_201_CREATED)
def register(data: RegisterIn, db: DB):
    """Account aanmaken. Je bent daarna meteen ingelogd."""
    # Na een naamswijziging mag niemand via de oude naam admin worden.
    if data.username.lower() in config.ADMIN_USERNAMES:
        raise HTTPException(status.HTTP_409_CONFLICT, "Deze gebruikersnaam is gereserveerd")
    taken = db.scalar(
        select(Player).where(
            or_(func.lower(Player.username) == data.username.lower(), func.lower(Player.email) == data.email.lower())
        )
    )
    if taken:
        raise HTTPException(status.HTTP_409_CONFLICT, "Gebruikersnaam of e-mail is al in gebruik")
    player = Player(username=data.username, email=data.email.lower(), password_hash=hash_password(data.password))
    db.add(player)
    db.commit()
    return _issue_token(db, player)


@router.post("/login", response_model=TokenOut)
def login(data: LoginIn, db: DB):
    """Inloggen met gebruikersnaam of e-mail."""
    ident = data.username.lower()
    player = db.scalar(select(Player).where(or_(func.lower(Player.username) == ident, Player.email == ident)))
    if player is None or not verify_password(data.password, player.password_hash):
        raise HTTPException(status.HTTP_401_UNAUTHORIZED, "Onjuiste gebruikersnaam of wachtwoord")
    db.execute(delete(AuthToken).where(AuthToken.player_id == player.id, AuthToken.expires_at < utcnow()))
    apply_admin_list(db, player)
    return _issue_token(db, player)


@router.post("/logout", status_code=status.HTTP_204_NO_CONTENT)
def logout(
    db: DB, _: CurrentPlayer, creds: HTTPAuthorizationCredentials = Depends(HTTPBearer())
):
    """Huidig token ongeldig maken."""
    db.execute(delete(AuthToken).where(AuthToken.token_hash == hash_token(creds.credentials)))
    db.commit()
