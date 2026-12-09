"""Instellingen, aan te passen via omgevingsvariabelen."""
import os

# SQLite standaard; voor MySQL bv. "mysql+pymysql://user:pass@localhost/sppr"
DATABASE_URL = os.getenv("DATABASE_URL", "sqlite:///./sppr.db")

# Vue dev-servers die de API mogen aanroepen (komma-gescheiden)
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
