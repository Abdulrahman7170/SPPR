from types import SimpleNamespace
import subprocess
from routers import testing


def test_button_requires_login(anonymous_client):
    assert anonymous_client.post("/tests/run").status_code == 401


def test_button_works_for_regular_account(client, monkeypatch):
    # Nabootsen voorkomt dat de tests zichzelf opnieuw starten.
    monkeypatch.setattr(testing.subprocess, "run", lambda *a, **k: SimpleNamespace(
        returncode=1, stdout="1 failed", stderr=""))
    response = client.post("/tests/run")
    assert response.status_code == 200
    assert response.json() == {"passed": False, "exit_code": 1, "output": "1 failed"}
    assert not testing.test_lock.locked()


def test_button_busy_and_timeout(client, monkeypatch):
    with testing.test_lock:
        assert client.post("/tests/run").status_code == 409
    def timeout(*args, **kwargs):
        raise subprocess.TimeoutExpired("pytest", 120)
    monkeypatch.setattr(testing.subprocess, "run", timeout)
    assert client.post("/tests/run").status_code == 504
    assert not testing.test_lock.locked()
