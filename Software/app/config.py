"""Instellingen, aan te passen via omgevingsvariabelen."""
import os

# SQLite standaard (lokaal). Online: PostgreSQL-link van Neon/Render, bv. "postgresql://user:pass@host/db"
DATABASE_URL = os.getenv("DATABASE_URL", "sqlite:///./sppr.db").strip()
# Neon en Render geven "postgres://" of "postgresql://"; SQLAlchemy moet weten dat het psycopg (v3) is.
for _prefix in ("postgres://", "postgresql://"):
    if DATABASE_URL.startswith(_prefix):
        DATABASE_URL = "postgresql+psycopg://" + DATABASE_URL[len(_prefix):]
        break

# Vue dev-servers die de API mogen aanroepen (komma-gescheiden)
# Gebruikersnamen die vanzelf admin worden (komma-gescheiden), bv. "koen,jarno". Online: Render > Environment.
ADMIN_USERNAMES = {u.strip().lower() for u in os.getenv("ADMIN_USERNAMES", "").split(",") if u.strip()}

CORS_ORIGINS = [
    o.strip()
    for o in os.getenv("CORS_ORIGINS", "http://localhost:5173,http://localhost:8080").split(",")
    if o.strip()
]

# Hoe lang een login-token geldig is (uren)
ACCESS_TOKEN_HOURS = int(os.getenv("ACCESS_TOKEN_HOURS", "168"))

# Hoe lang een game-sessie open mag staan voordat de score niet meer wordt aangenomen (minuten)
GAME_SESSION_MINUTES = int(os.getenv("GAME_SESSION_MINUTES", "120"))

# Grenzen om onzin-scores te weigeren
MAX_SCORE = int(os.getenv("MAX_SCORE", "100000"))
MAX_COINS_PER_GAME = int(os.getenv("MAX_COINS_PER_GAME", "10000"))

# Naam van het URL-protocol waarmee de website de game opent: coincollector://start?token=...
GAME_PROTOCOL = os.getenv("GAME_PROTOCOL", "coincollector")
