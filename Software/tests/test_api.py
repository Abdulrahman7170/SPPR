import os
import tempfile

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
    assert client.patch("/players/me", json={"password": "nieuw123"}, headers=auth).status_code == 400
    assert client.patch("/players/me", json={"password": "nieuw123", "current_password": "geheim123"}, headers=auth).status_code == 200
    assert client.post("/auth/login", json={"username": "wijzig", "password": "nieuw123"}).status_code == 200
    assert client.post("/auth/logout", headers=auth).status_code == 204
    assert client.get("/players/me", headers=auth).status_code == 401
