from collections.abc import Iterator
from datetime import UTC, datetime

from sqlalchemy import create_engine, inspect, text
from sqlalchemy.orm import DeclarativeBase, Session, sessionmaker

from app import config

if config.DATABASE_URL.startswith("sqlite"):
    engine = create_engine(config.DATABASE_URL, connect_args={"check_same_thread": False})
else:
    # online database: controleer verbindingen voor gebruik (Neon sluit stille verbindingen)
    engine = create_engine(config.DATABASE_URL, pool_pre_ping=True, pool_recycle=300)
SessionLocal = sessionmaker(bind=engine, autoflush=False, expire_on_commit=False)


class Base(DeclarativeBase):
    pass


def upgrade_schema() -> None:
    """Voegt kolommen toe die in de code staan maar nog niet in een bestaande database.
    Zo hoeft niemand sppr.db te verwijderen na een update."""
    insp = inspect(engine)
    with engine.begin() as conn:
        for table in Base.metadata.sorted_tables:
            if not insp.has_table(table.name):
                continue
            existing = {c["name"] for c in insp.get_columns(table.name)}
            for col in table.columns:
                if col.name in existing:
                    continue
                col_type = col.type.compile(dialect=engine.dialect)
                default = getattr(col.default, "arg", None)
                if isinstance(default, bool):
                    value = ("TRUE" if default else "FALSE") if engine.dialect.name == "postgresql" else int(default)
                    default_sql = f" NOT NULL DEFAULT {value}"
                elif isinstance(default, (int, float)):
                    default_sql = f" NOT NULL DEFAULT {default}"
                elif isinstance(default, str):
                    default_sql = " NOT NULL DEFAULT '" + default.replace("'", "''") + "'"
                else:
                    default_sql = ""  # geen vaste standaardwaarde: kolom mag leeg zijn
                conn.execute(text(f'ALTER TABLE "{table.name}" ADD COLUMN "{col.name}" {col_type}{default_sql}'))


def utcnow() -> datetime:
    """Huidige tijd in UTC zonder tijdzone-info (SQLite slaat geen tijdzone op)."""
    return datetime.now(UTC).replace(tzinfo=None)


def get_db() -> Iterator[Session]:
    db = SessionLocal()
    try:
        yield db
    finally:
        db.close()
