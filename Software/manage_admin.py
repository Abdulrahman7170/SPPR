"""Maak een account lokaal admin of trek die rechten weer in."""

if __name__ == "__main__":
    from run import ensure_dependencies
    ensure_dependencies(__file__)

import argparse
from getpass import getpass
from sqlalchemy import select

from auth_service import register_user
from database import initialize_database, make_engine, make_session_factory
from models import User
from schemas import UserCreate


def set_admin(session, username, enabled=True):
    user = session.scalar(select(User).where(User.username_key == username.strip().casefold()))
    if user is None:
        raise ValueError("Account niet gevonden.")
    user.is_admin = enabled
    session.commit()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--user", required=True)
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--create", action="store_true")
    group.add_argument("--revoke", action="store_true")
    args = parser.parse_args()
    engine = make_engine()
    try:
        initialize_database(engine)
        with make_session_factory(engine)() as session:
            if args.create:
                password = getpass("Nieuw wachtwoord (minimaal 10 tekens): ")
                if password != getpass("Herhaal wachtwoord: "):
                    raise ValueError("Wachtwoorden verschillen.")
                register_user(session, UserCreate(username=args.user, password=password))
            set_admin(session, args.user, not args.revoke)
        print("Adminrechten ingetrokken." if args.revoke else "Account is nu admin.")
    except ValueError:
        parser.exit(1, "Mislukt: controleer accountnaam en wachtwoord (10-128 tekens).\n")
    finally:
        engine.dispose()


if __name__ == "__main__":
    main()
