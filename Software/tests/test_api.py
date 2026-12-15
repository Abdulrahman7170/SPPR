import os
import tempfile
from concurrent.futures import ThreadPoolExecutor
from threading import Barrier

os.environ["DATABASE_URL"] = "sqlite:///" + os.path.join(tempfile.mkdtemp(), "test.db")

import pytest  # noqa: E402
from fastapi.testclient import TestClient  # noqa: E402

from app.main import app  # noqa: E402


@pytest.fixture(scope="module")
def client():
    with TestClient(app) as c:
        yield c


def register(client, name):
    r = client.post("/auth/register", json={"username": name, "email": f"{name}@test.nl", "password": "geheim123"})
    assert r.status_code == 201, r.text
    return {"Authorization": f"Bearer {r.json()['access_token']}"}


def play(client, auth, score, coins, golden=0, use=None):
    r = client.post("/game/sessions", json={"use_upgrades": use or []}, headers=auth)
    assert r.status_code == 201, r.text
    game = {"X-Game-Token": r.json()["game_token"]}
    r = client.post("/game/session/finish", headers=game,
                    json={"score": score, "coins_collected": coins, "golden_coins_collected": golden, "duration_seconds": 60})
    assert r.status_code == 200, r.text
    return r.json()


def test_register_login_me(client):
    register(client, "koen")
    assert client.post("/auth/register", json={"username": "KOEN", "email": "x@y.nl", "password": "geheim123"}).status_code == 409
    assert client.post("/auth/login", json={"username": "koen", "password": "fout"}).status_code == 401
    r = client.post("/auth/login", json={"username": "koen@test.nl", "password": "geheim123"})
    assert r.status_code == 200
    auth = {"Authorization": f"Bearer {r.json()['access_token']}"}
    me = client.get("/players/me", headers=auth).json()
    assert me["username"] == "koen" and me["coins"] == 0
    assert client.get("/players/me").status_code == 401


def test_game_flow_scores_and_coins(client):
    auth = register(client, "jarno")
    r = client.post("/game/sessions", json={}, headers=auth).json()
    game = {"X-Game-Token": r["game_token"]}
    s = client.get("/game/session", headers=game).json()
    assert s["username"] == "jarno" and s["status"] == "started"

    res = client.post("/game/session/finish", headers=game,
                      json={"score": 150, "coins_collected": 60, "golden_coins_collected": 5}).json()
    assert res["coins_balance"] == 60 and res["new_highscore"] is True
    assert client.get("/game/session", headers=game).status_code == 409
    # tweede keer insturen mag niet
    assert client.post("/game/session/finish", headers=game, json={"score": 999, "coins_collected": 1}).status_code == 409

    play(client, auth, 80, 40)
    assert client.get("/players/me/coins", headers=auth).json() == {"coins": 100, "total_coins_collected": 100}
    scores = client.get("/players/me/scores", headers=auth).json()
    assert [x["score"] for x in scores] == [80, 150]
    hist = client.get("/players/me/coins/history", headers=auth).json()
    assert [h["amount"] for h in hist] == [40, 60]


def test_invalid_scores_rejected(client):
    auth = register(client, "cheater")
    game = {"X-Game-Token": client.post("/game/sessions", json={}, headers=auth).json()["game_token"]}
    assert client.post("/game/session/finish", headers=game, json={"score": -1, "coins_collected": 0}).status_code == 422
    assert client.post("/game/session/finish", headers=game,
                       json={"score": 10, "coins_collected": 1, "golden_coins_collected": 2}).status_code == 422
    assert client.get("/game/session", headers={"X-Game-Token": "nep"}).status_code == 401
    assert client.get("/game/session", headers=game).status_code == 200
    assert client.get("/players/me/scores", headers=auth).json() == []


def test_shop_and_loadout(client):
    auth = register(client, "jens")
    shop = client.get("/shop/upgrades").json()
    assert {u["code"] for u in shop} >= {"magnet", "golden_skin"}

    assert client.post("/shop/upgrades/magnet/buy", json={}, headers=auth).status_code == 402
    play(client, auth, 500, 400)

    r = client.post("/shop/upgrades/magnet/buy", json={"quantity": 2}, headers=auth).json()
    assert r["quantity_owned"] == 2 and r["coins_left"] == 300
    assert client.post("/shop/upgrades/golden_skin/buy", json={}, headers=auth).json()["coins_left"] == 50
    assert client.post("/shop/upgrades/golden_skin/buy", json={}, headers=auth).status_code == 409
    assert client.post("/shop/upgrades/bestaatniet/buy", json={}, headers=auth).status_code == 404

    # add-ons gaan mee naar de game, met effect-waarden; personage apart
    assert client.put("/players/me/character", json={"code": "golden_skin"}, headers=auth).status_code == 200
    start = client.post("/game/sessions", json={"use_upgrades": ["magnet"]}, headers=auth).json()
    assert start["loadout"] == ["magnet"] and start["character"] == "golden_skin"
    assert start["launch_url"].startswith("coincollector://start?token=")
    sess = client.get("/game/session", headers={"X-Game-Token": start["game_token"]}).json()
    assert sess["character"] == "golden_skin"
    assert sess["upgrades"][0]["code"] == "magnet" and sess["upgrades"][0]["effect"]["radius"] > 0
    mine = {u["upgrade"]["code"]: u["quantity"] for u in client.get("/players/me/upgrades", headers=auth).json()}
    assert mine == {"magnet": 1, "golden_skin": 1}
    assert client.post("/game/sessions", json={"use_upgrades": ["extra_time"]}, headers=auth).status_code == 409


def test_characters(client):
    auth = register(client, "kiezer")
    chars = {c["code"]: c for c in client.get("/players/me/characters", headers=auth).json()}
    assert chars["default"]["owned"] and chars["default"]["selected"]
    assert not chars["robot"]["owned"]
    assert client.put("/players/me/character", json={"code": "robot"}, headers=auth).status_code == 403
    assert client.put("/players/me/character", json={"code": "magnet"}, headers=auth).status_code == 404
    assert {u["category"] for u in client.get("/shop/upgrades?category=perk").json()} == {"perk"}


def test_join_code_and_status_polling(client):
    auth = register(client, "joiner")
    start = client.post("/game/sessions", json={}, headers=auth).json()
    sid = start["session_id"]
    assert client.get(f"/game/sessions/{sid}", headers=auth).json()["status"] == "started"

    # game: speler typt de code in (kleine letters mag)
    joined = client.post("/game/join", json={"code": start["join_code"].lower()}).json()
    assert joined["username"] == "joiner"
    game = {"X-Game-Token": joined["game_token"]}
    assert client.post("/game/join", json={"code": start["join_code"]}).status_code == 404  # maar 1x bruikbaar

    client.post("/game/session/finish", headers=game, json={"score": 321, "coins_collected": 7, "level": 2})
    st = client.get(f"/game/sessions/{sid}", headers=auth).json()
    assert st["status"] == "finished" and st["score"]["score"] == 321 and st["score"]["level"] == 2

    other = register(client, "nieuwsgierig")
    assert client.get(f"/game/sessions/{sid}", headers=other).status_code == 404

    lvl2 = client.get("/scores/leaderboard?level=2").json()
    assert [e["username"] for e in lvl2] == ["joiner"]


def test_expired_session_refuses_link_code_and_score(client, monkeypatch):
    from app import config

    auth = register(client, "verlopen")
    monkeypatch.setattr(config, "GAME_SESSION_MINUTES", -1)
    start = client.post("/game/sessions", json={}, headers=auth).json()
    game = {"X-Game-Token": start["game_token"]}
    assert client.get("/game/session", headers=game).status_code == 410
    assert client.post("/game/join", json={"code": start["join_code"]}).status_code == 404
    result = client.post("/game/session/finish", headers=game, json={"score": 1, "coins_collected": 1})
    assert result.status_code == 410
    assert client.get("/players/me/scores", headers=auth).json() == []


def simultaneous_posts(client, path, *requests):
    barrier = Barrier(len(requests), timeout=10)

    def post(kwargs):
        barrier.wait()
        return client.post(path, **kwargs)

    with ThreadPoolExecutor(max_workers=len(requests)) as pool:
        return list(pool.map(post, requests))


def test_simultaneous_join_and_finish_are_single_use(client):
    auth = register(client, "dubbel")
    start = client.post("/game/sessions", json={}, headers=auth).json()
    code = {"json": {"code": start["join_code"]}}
    joins = simultaneous_posts(client, "/game/join", code, code)
    assert sorted(r.status_code for r in joins) == [200, 404]

    old = {"X-Game-Token": start["game_token"]}
    score = {"score": 12, "coins_collected": 3, "golden_coins_collected": 1, "duration_seconds": 60}
    assert client.get("/game/session", headers=old).status_code == 401
    assert client.post("/game/session/finish", headers=old, json=score).status_code == 401

    token = next(r.json()["game_token"] for r in joins if r.status_code == 200)
    finish = {"headers": {"X-Game-Token": token}, "json": score}
    results = simultaneous_posts(client, "/game/session/finish", finish, finish)
    assert sorted(r.status_code for r in results) == [200, 409]
    saved = client.get("/players/me/scores", headers=auth).json()
    assert len(saved) == 1
    status = client.get(f"/game/sessions/{start['session_id']}", headers=auth).json()
    assert status["score"] == saved[0] and status["status"] == "finished"
    assert client.get("/players/me/coins", headers=auth).json() == {"coins": 3, "total_coins_collected": 3}
    assert len(client.get("/players/me/coins/history", headers=auth).json()) == 1


def test_code_redemption_revokes_an_already_authenticated_finish(client):
    from fastapi import HTTPException

    from app.database import SessionLocal
    from app.deps import get_game_session
    from app.routers.game import finish_session
    from app.schemas import GameResultIn

    auth = register(client, "ingehaald")
    start = client.post("/game/sessions", json={}, headers=auth).json()
    with SessionLocal() as db:
        # Tussen de authenticatie en het opslaan gebruikt een tweede client de code.
        session = get_game_session(db, start["game_token"])
        assert client.post("/game/join", json={"code": start["join_code"]}).status_code == 200
        with pytest.raises(HTTPException) as error:
            finish_session(GameResultIn(score=1, coins_collected=1), session, db)
        assert error.value.status_code == 401
    assert client.get("/players/me/scores", headers=auth).json() == []


def test_two_starts_cannot_spend_the_same_boost(client):
    auth = register(client, "laatste_boost")
    play(client, auth, 50, 50)
    assert client.post("/shop/upgrades/magnet/buy", json={}, headers=auth).status_code == 200
    request = {"headers": auth, "json": {"use_upgrades": ["magnet", "magnet"]}}
    starts = simultaneous_posts(client, "/game/sessions", request, request)
    assert sorted(r.status_code for r in starts) == [201, 409]
    assert next(r.json()["loadout"] for r in starts if r.status_code == 201) == ["magnet"]
    assert client.get("/players/me/upgrades", headers=auth).json() == []


def test_concurrent_sessions_add_both_rewards(client):
    auth = register(client, "speler_twee_potjes")
    requests = []
    for coins in (3, 5):
        start = client.post("/game/sessions", json={}, headers=auth).json()
        requests.append({
            "headers": {"X-Game-Token": start["game_token"]},
            "json": {"score": coins, "coins_collected": coins},
        })
    results = simultaneous_posts(client, "/game/session/finish", *requests)
    assert all(r.status_code == 200 for r in results)
    assert max(r.json()["coins_balance"] for r in results) == 8
    assert client.get("/players/me/coins", headers=auth).json() == {"coins": 8, "total_coins_collected": 8}
    history = client.get("/players/me/coins/history", headers=auth).json()
    assert sorted(row["amount"] for row in history) == [3, 5]
    assert history[0]["balance_after"] == 8


def test_leaderboard_dashboard_profile(client):
    a = register(client, "abdul")
    play(client, a, 9000, 10)
    play(client, a, 100, 10)
    board = client.get("/scores/leaderboard?limit=3").json()
    assert board[0]["username"] == "abdul" and board[0]["best_score"] == 9000 and board[0]["rank"] == 1
    assert len({e["player_id"] for e in board}) == len(board)  # één regel per speler

    dash = client.get("/players/me/dashboard", headers=a).json()
    assert dash["best_score"] == 9000 and dash["games_played"] == 2 and dash["rank"] == 1
    pid = dash["player"]["id"]
    prof = client.get(f"/players/{pid}").json()
    assert prof["best_score"] == 9000 and "email" not in prof
    assert len(client.get(f"/players/{pid}/scores").json()) == 2
    assert client.get("/players/99999").status_code == 404


def test_update_account_and_logout(client):
    auth = register(client, "wijzig")
    assert client.patch("/players/me", json={"username": "nieuwe_naam"}, headers=auth).status_code == 200
    assert client.post("/auth/login", json={"username": "nieuwe_naam", "password": "geheim123"}).status_code == 200
    assert client.patch("/players/me", json={"password": "nieuw123"}, headers=auth).status_code == 400
    assert client.patch("/players/me", json={"password": "nieuw123", "current_password": "geheim123"}, headers=auth).status_code == 200
    assert client.post("/auth/login", json={"username": "nieuwe_naam", "password": "nieuw123"}).status_code == 200
    assert client.post("/auth/logout", headers=auth).status_code == 204
    assert client.get("/players/me", headers=auth).status_code == 401


def test_rename_keeps_player_scores_and_game_session(client):
    auth = register(client, "oude_naam")
    play(client, auth, 420, 12)
    original = client.get("/players/me", headers=auth).json()
    session = client.post("/game/sessions", json={}, headers=auth).json()
    game = {"X-Game-Token": session["game_token"]}

    updated = client.patch("/players/me", json={"username": "Nieuwe.Speler-1"}, headers=auth)
    assert updated.status_code == 200
    assert updated.json() == {**original, "username": "Nieuwe.Speler-1"}
    assert client.get("/players/me", headers=auth).json() == updated.json()
    assert client.get("/game/session", headers=game).json()["username"] == "Nieuwe.Speler-1"
    board = client.get("/scores/leaderboard?limit=100").json()
    entry = next(row for row in board if row["player_id"] == original["id"])
    assert entry["username"] == "Nieuwe.Speler-1" and entry["best_score"] == 420

    assert client.post("/auth/logout", headers=auth).status_code == 204
    assert client.post("/auth/login", json={"username": "oude_naam", "password": "geheim123"}).status_code == 401
    login = client.post("/auth/login", json={"username": "nieuwe.speler-1", "password": "geheim123"})
    assert login.status_code == 200 and login.json()["player"] == updated.json()


def test_rename_allows_changing_only_capitalization(client):
    auth = register(client, "hoofdletters")
    response = client.patch("/players/me", json={"username": "HoofdLetters"}, headers=auth)
    assert response.status_code == 200 and response.json()["username"] == "HoofdLetters"
    assert client.get("/players/me", headers=auth).json()["username"] == "HoofdLetters"


def test_rename_rejects_another_players_name_case_insensitively(client):
    auth = register(client, "speler_a")
    register(client, "speler_b")
    original = client.get("/players/me", headers=auth).json()
    conflict = client.patch("/players/me", json={"username": "Speler_B", "email": "ander@test.nl"}, headers=auth)
    assert conflict.status_code == 409
    assert client.get("/players/me", headers=auth).json() == original


def test_rename_requires_login_and_valid_username(client):
    assert client.patch("/players/me", json={"username": "zonder_login"}).status_code == 401
    auth = register(client, "geldige_naam")
    for invalid in ("", "ab", "a" * 33, "met spatie", "naam@site.nl"):
        assert client.patch("/players/me", json={"username": invalid}, headers=auth).status_code == 422
    assert client.get("/players/me", headers=auth).json()["username"] == "geldige_naam"


def test_players_overview_and_stats(client):
    a = register(client, "statsman")
    play(client, a, 777, 33)
    players = client.get("/players").json()
    me = next(p for p in players if p["username"] == "statsman")
    assert me["best_score"] == 777 and me["games_played"] == 1 and "email" not in me
    assert players == sorted(players, key=lambda p: -p["best_score"])
    st = client.get("/players/stats").json()
    assert st["total_players"] >= 1 and st["total_coins_collected"] >= 33 and st["highest_score"] >= 777
    assert "jump_boost" in {u["code"] for u in client.get("/shop/upgrades?category=boost").json()}


def make_admin(name):
    from sqlalchemy import select

    from app.database import SessionLocal
    from app.models import Player

    with SessionLocal() as db:
        db.scalar(select(Player).where(Player.username == name)).is_admin = True
        db.commit()


def test_admin_required(client):
    auth = register(client, "gewoon")
    assert client.get("/admin/players", headers=auth).status_code == 403
    assert client.post("/admin/upgrades", headers=auth, json={"code": "x1", "name": "X", "price": 1}).status_code == 403
    assert client.get("/players/me", headers=auth).json()["is_admin"] is False


def test_admin_shop_crud(client):
    admin = register(client, "beheerder")
    make_admin("beheerder")
    new = {"code": "shield", "name": "Schild", "price": 80, "category": "boost", "effect": {"duration_seconds": 10}}
    r = client.post("/admin/upgrades", headers=admin, json=new)
    assert r.status_code == 201 and r.json()["active"] is True
    assert client.post("/admin/upgrades", headers=admin, json=new).status_code == 409
    assert "shield" in {u["code"] for u in client.get("/shop/upgrades").json()}

    r = client.patch("/admin/upgrades/shield", headers=admin, json={"price": 90, "description": "Beschermt je"})
    assert r.json()["price"] == 90 and r.json()["description"] == "Beschermt je"

    # uit de shop halen (zacht), daarna terugzetten, daarna permanent weg
    assert client.delete("/admin/upgrades/shield", headers=admin).status_code == 204
    assert "shield" not in {u["code"] for u in client.get("/shop/upgrades").json()}
    assert "shield" in {u["code"] for u in client.get("/admin/upgrades", headers=admin).json()}
    assert client.patch("/admin/upgrades/shield", headers=admin, json={"active": True}).json()["active"] is True
    assert client.delete("/admin/upgrades/shield?permanent=true", headers=admin).status_code == 204
    assert client.patch("/admin/upgrades/shield", headers=admin, json={"price": 1}).status_code == 404


def test_admin_players_coins_upgrades_scores(client):
    admin = register(client, "baas")
    make_admin("baas")
    target = register(client, "doelwit")
    tid = client.get("/players/me", headers=target).json()["id"]

    assert client.post(f"/admin/players/{tid}/coins", headers=admin, json={"amount": 500}).json()["coins"] == 500
    assert client.post(f"/admin/players/{tid}/coins", headers=admin, json={"amount": -9999}).status_code == 409
    owned = client.post(f"/admin/players/{tid}/upgrades", headers=admin, json={"code": "magnet", "quantity": 3}).json()
    assert owned[0]["quantity"] == 3
    assert client.delete(f"/admin/players/{tid}/upgrades/magnet", headers=admin).status_code == 204
    assert client.get("/players/me/upgrades", headers=target).json() == []

    s = client.post(f"/admin/players/{tid}/scores", headers=admin, json={"score": 1234, "coins_collected": 10, "add_coins_to_balance": True})
    assert s.status_code == 201
    assert client.get("/players/me/coins", headers=target).json()["coins"] == 510
    assert client.delete(f"/admin/scores/{s.json()['id']}", headers=admin).status_code == 204
    assert client.get("/players/me/scores", headers=target).json() == []

    assert client.patch(f"/admin/players/{tid}", headers=admin, json={"is_admin": True}).json()["is_admin"] is True
    me = client.get("/players/me", headers=admin).json()["id"]
    assert client.delete(f"/admin/players/{me}", headers=admin).status_code == 409
    assert client.delete(f"/admin/players/{tid}", headers=admin).status_code == 204
    assert client.get(f"/players/{tid}").status_code == 404
    assert client.get("/players/me", headers=target).status_code == 401  # token is mee verwijderd


def test_player_deletes_own_things(client):
    auth = register(client, "opruimer")
    play(client, auth, 50, 200)  # sessie verwijst naar deze score
    sid = client.get("/players/me/scores", headers=auth).json()[0]["id"]
    assert client.delete(f"/players/me/scores/{sid}", headers=auth).status_code == 204
    assert client.delete(f"/players/me/scores/{sid}", headers=auth).status_code == 404

    client.post("/shop/upgrades/robot/buy", json={}, headers=auth)
    client.put("/players/me/character", json={"code": "robot"}, headers=auth)
    assert client.delete("/players/me/upgrades/robot", headers=auth).status_code == 204
    assert client.get("/players/me", headers=auth).json()["selected_character"] == "default"

    assert client.delete("/players/me", headers=auth).status_code == 204
    assert client.post("/auth/login", json={"username": "opruimer", "password": "geheim123"}).status_code == 401


def test_upgrade_schema_adds_missing_column(tmp_path):
    import sqlite3

    from sqlalchemy import create_engine, inspect

    import app.database as database

    path = tmp_path / "oud.db"
    con = sqlite3.connect(path)
    con.execute("CREATE TABLE players (id INTEGER PRIMARY KEY, username VARCHAR(32), email VARCHAR(255), "
                "password_hash VARCHAR(255), coins INTEGER, total_coins_collected INTEGER, created_at DATETIME)")
    con.commit()
    con.close()
    old_engine = database.engine
    database.engine = create_engine(f"sqlite:///{path}")
    try:
        database.upgrade_schema()
        cols = {c["name"] for c in inspect(database.engine).get_columns("players")}
        assert {"is_admin", "selected_character"} <= cols
    finally:
        database.engine.dispose()
        database.engine = old_engine


def test_admin_usernames_env(client, monkeypatch):
    from app import config
    import uuid
    naam = "baas" + uuid.uuid4().hex[:6]
    h = register(client, naam.upper())
    monkeypatch.setattr(config, "ADMIN_USERNAMES", {naam})
    assert client.get("/players/me", headers=h).json()["is_admin"] is True
    assert client.get("/admin/players", headers=h).status_code == 200
    h2 = register(client, "gewoon" + uuid.uuid4().hex[:6])
    assert client.get("/players/me", headers=h2).json()["is_admin"] is False


def test_admin_name_stays_reserved_after_rename(client, monkeypatch):
    from app import config

    admin = register(client, "teamlid")
    player = register(client, "andere_speler")
    monkeypatch.setattr(config, "ADMIN_USERNAMES", {"teamlid"})
    changed = client.patch("/players/me", json={"username": "nieuw_teamlid"}, headers=admin)
    assert changed.status_code == 200 and changed.json()["is_admin"] is True
    assert client.patch("/players/me", json={"username": "TeamLid"}, headers=player).status_code == 409
    assert client.get("/players/me", headers=player).json()["is_admin"] is False
    signup = {"username": "TEAMLID", "email": "tweede@test.nl", "password": "geheim123"}
    assert client.post("/auth/register", json=signup).status_code == 409
    assert client.patch("/players/me", json={"username": "TeamLid"}, headers=admin).status_code == 200
