"""Controleer de Unreal-koppeling met een eenmalige lokale testserver."""
import argparse
from datetime import datetime, timedelta, timezone
from http.server import BaseHTTPRequestHandler, HTTPServer
import json
import os
from pathlib import Path
import secrets
import subprocess
from tempfile import TemporaryDirectory
from threading import Thread


class ProefAPI(BaseHTTPRequestHandler):
    timeout = 5

    def log_message(self, *args):
        pass

    def antwoord(self, http_code, **data):
        body = json.dumps(data).encode()
        self.send_response(http_code)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def geldig(self, pad):
        if self.path != pad or self.headers.get("X-Game-Token") != self.server.token:
            self.server.fout = "Onjuist adres of speltoken."
            self.antwoord(401)
            return False
        return True

    def do_GET(self):
        if self.geldig("/game/session"):
            self.server.gestart = True
            einde = datetime.now(timezone.utc) + timedelta(minutes=10)
            self.antwoord(200, session_id=1, player_id=1, username="Proefspeler", status="started",
                          expires_at=einde.isoformat(), character="default", loadout=["magnet"],
                          upgrades=[{"code": "magnet", "effect": {"radius": 500, "duration_seconds": 15}}])

    def do_POST(self):
        if not self.geldig("/game/session/finish"):
            return
        if not self.server.gestart or self.server.score is not None:
            self.server.fout = "Score zonder sessie of meer dan een keer verstuurd."
            return self.antwoord(409)
        try:
            lengte = int(self.headers.get("Content-Length", 0))
            if not 0 < lengte <= 4096:
                raise ValueError
            data = json.loads(self.rfile.read(lengte))
            velden = ("score", "coins_collected", "golden_coins_collected", "level", "duration_seconds")
            punten, munten, goud, level, tijd = (data[k] for k in velden)
            if (not all(type(data[k]) is int for k in velden)
                    or not 0 <= goud <= munten <= 10000 or not 0 <= punten <= 100000
                    or level != 1 or not 0 <= tijd <= 60 or punten != munten + 9 * goud):
                raise ValueError
        except (ValueError, KeyError, TypeError):
            self.server.fout = "Controleer punten, munten, goud, level en speelduur."
            return self.antwoord(422)
        self.server.score = punten, munten, goud, tijd
        self.antwoord(200, score=data, coins_earned=munten, coins_balance=munten, new_highscore=True)


def speel(args, api, log):
    opdracht = [args.editor, args.project, "-game", "-nullrhi", "-nosound", "-unattended",
                "-NoSplash", "-NoLiveCoding", "-NoAnalytics", "-NoMCP", "-NoSteam",
                "-UseFixedTimeStep", "-FPS=30", "-seconds=95", f"-abslog={log}"]
    omgeving = dict(os.environ, SPPR_GAME_TOKEN=api.token,
                    SPPR_API_URL=f"http://127.0.0.1:{api.server_port}")
    proces = subprocess.run(opdracht, env=omgeving, timeout=300, creationflags=subprocess.CREATE_NO_WINDOW,
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    if proces.returncode:
        raise ValueError(f"Unreal is gestopt met foutcode {proces.returncode}.")
    if api.fout:
        raise ValueError(api.fout)
    if not api.gestart:
        raise ValueError("Geen sessie ontvangen. Controleer de spelmodule en startmap MainMenu.")
    if api.score is None:
        raise ValueError("Sessie gestart zonder eindscore. Controleer de map Main en de timer.")
    if not log.is_file() or b"SPPR: score saved" not in log.read_bytes():
        raise ValueError("Score ontvangen maar de bevestiging ontbreekt in Unreal.")
    punten, munten, goud, tijd = api.score
    afloop = "Vroege finish" if tijd < 60 else "Timer afgelopen"
    return (f"OK - {afloop} na {tijd} s. Een score bevestigd op level 1. "
            f"{punten} punten, {munten} munten waarvan {goud} goud.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for naam in ("editor", "project", "report"):
        parser.add_argument("--" + naam, required=True, type=Path)
    args = parser.parse_args()
    try:
        with HTTPServer(("127.0.0.1", 0), ProefAPI) as api, TemporaryDirectory() as mapnaam:
            api.token = secrets.token_urlsafe(32)
            api.gestart, api.score, api.fout = False, None, None
            Thread(target=api.serve_forever, daemon=True).start()
            try:
                resultaat = speel(args, api, Path(mapnaam) / "proef.log")
            finally:
                api.shutdown()
    except subprocess.TimeoutExpired:
        resultaat = "FOUT - Na vijf minuten gestopt. Sluit Unreal en probeer het opnieuw."
    except OSError:
        resultaat = "FOUT - Controleer Unreal, het projectbestand en toegang tot de tijdelijke map."
    except ValueError as fout:
        resultaat = f"FOUT - {fout}"
    regel = "Lokale proefronde - " + resultaat
    print(regel)
    with args.report.open("a", encoding="utf-8") as verslag:
        print(regel, file=verslag)
    return 0 if resultaat.startswith("OK") else 1


if __name__ == "__main__":
    raise SystemExit(main())
