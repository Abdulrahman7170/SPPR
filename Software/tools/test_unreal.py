"""Speel één echt Unreal-potje tegen FastAPI met een tijdelijke SQLite-database."""
import argparse
import os
from pathlib import Path
import secrets
import socket
import subprocess
import sys
import tempfile
from threading import Thread
import time

import httpx
import uvicorn


def check_game(host, editor, project):
    client = httpx.Client(base_url=host, trust_env=False)
    for _ in range(100):
        try:
            if client.get("/health").is_success:
                break
        except httpx.ConnectError:
            pass
        time.sleep(0.1)
    else:
        raise RuntimeError("Lokale API start niet")

    account = client.post("/auth/register", json={
        "username": "UnrealTest", "email": "test@example.com", "password": secrets.token_hex(16),
    }).raise_for_status().json()
    client.headers["Authorization"] = "Bearer " + account["access_token"]

    # Geef het testaccount via een eerdere ronde precies genoeg saldo.
    seed = client.post("/game/sessions", json={}).raise_for_status().json()
    client.post("/game/session/finish", headers={"X-Game-Token": seed["game_token"]},
                json={"score": 375, "coins_collected": 375}).raise_for_status()
    effects = ["magnet", "double_coins", "extra_time"]
    for item in [*effects, "robot"]:
        client.post(f"/shop/upgrades/{item}/buy", json={"quantity": 1}).raise_for_status()
    client.put("/players/me/character", json={"code": "robot"}).raise_for_status()
    game = client.post("/game/sessions", json={"use_upgrades": effects}).raise_for_status().json()

    # Een magneet verzamelt de munten bij de spawn, ook zonder toetsenbord.
    run = subprocess.run(
        [editor, project, "-game", "-nullrhi", "-nosound", "-unattended", "-NoSplash",
         "-NoLiveCoding", "-UseFixedTimeStep", "-FPS=30", "-seconds=95"],
        env={**os.environ, "SPPR_GAME_TOKEN": game["game_token"], "SPPR_API_URL": host},
        timeout=240, creationflags=subprocess.CREATE_NO_WINDOW,
    )
    run.check_returncode()
    result = client.get("/game/sessions/{}".format(game["session_id"])).raise_for_status().json()
    assert result["status"] == "finished", result
    score = result["score"]
    assert score["duration_seconds"] == 70 and score["level"] == 1, score
    assert score["score"] > 0 and score["coins_collected"] > 0, score
    assert score["coins_collected"] == 2 * score["score"] - 9 * score["golden_coins_collected"], score
    balance = client.get("/players/me/coins").raise_for_status().json()
    assert balance["coins"] == score["coins_collected"], balance
    assert len(client.get("/players/me/scores").json()) == 2
    print("Unreal -> FastAPI -> account OK", score, balance)
    client.close()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("editor", type=Path)
    parser.add_argument("project", type=Path, help="De .uproject uit Build-Arena.ps1")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as folder, socket.socket() as sock:
        sock.bind(("127.0.0.1", 0))
        port = sock.getsockname()[1]
        os.environ["DATABASE_URL"] = "sqlite:///" + Path(folder, "test.db").as_posix()
        os.environ["ADMIN_USERNAMES"] = ""
        sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
        from app.main import app
        from app.database import engine

        server = uvicorn.Server(uvicorn.Config(app, log_level="warning"))
        thread = Thread(target=server.run, kwargs={"sockets": [sock]}, daemon=True)
        thread.start()
        try:
            check_game(f"http://127.0.0.1:{port}", args.editor.resolve(), args.project.resolve())
        finally:
            server.should_exit = True
            thread.join(timeout=10)
            engine.dispose()
