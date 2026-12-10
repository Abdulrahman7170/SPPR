"""Maak een speler beheerder (admin), of haal de rechten weg.

    python -m app.make_admin koen           -> koen wordt admin
    python -m app.make_admin koen --remove  -> koen is geen admin meer
    python -m app.make_admin --list         -> toon alle admins

Of dubbelklik/gebruik: Maak-Admin.cmd koen
"""
import sys

from sqlalchemy import func, select

from app.database import Base, SessionLocal, engine, upgrade_schema
from app.models import Player


def main(argv: list[str]) -> int:
    Base.metadata.create_all(engine)
    upgrade_schema()
    with SessionLocal() as db:
        if not argv or argv[0] in ("-h", "--help"):
            print(__doc__)
            return 1
        if argv[0] == "--list":
            admins = db.scalars(select(Player.username).where(Player.is_admin)).all()
            print("Admins:", ", ".join(admins) if admins else "(geen)")
            return 0
        name = argv[0]
        player = db.scalar(select(Player).where(func.lower(Player.username) == name.lower()))
        if player is None:
            print(f"Speler '{name}' bestaat niet. Maak eerst een account aan (website of /auth/register).")
            return 1
        player.is_admin = "--remove" not in argv
        db.commit()
        print(f"{player.username} is nu {'admin' if player.is_admin else 'geen admin meer'}.")
        return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
