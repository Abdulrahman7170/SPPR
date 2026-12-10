from contextlib import asynccontextmanager

from fastapi import FastAPI
from fastapi.middleware.cors import CORSMiddleware

from app import config
from app.database import Base, SessionLocal, engine, upgrade_schema
from app.routers import admin, auth, game, players, scores, shop
from app.seed import seed_upgrades


@asynccontextmanager
async def lifespan(_: FastAPI):
    Base.metadata.create_all(engine)
    upgrade_schema()
    with SessionLocal() as db:
        seed_upgrades(db)
    yield


app = FastAPI(
    title="SPPR Coin Collector API",
    description="Backend voor de Coin Collector-game (Unreal) en de website (Vue).",
    version="1.0.0",
    lifespan=lifespan,
)

app.add_middleware(
    CORSMiddleware,
    allow_origins=config.CORS_ORIGINS,
    allow_credentials=True,
    allow_methods=["*"],
    allow_headers=["*"],
)

for r in (auth.router, players.router, scores.router, shop.router, game.router, admin.router):
    app.include_router(r)


@app.get("/health", tags=["Status"])
def health():
    return {"status": "ok"}
