import pytest
from conftest import authenticate
from manage_admin import set_admin


@pytest.mark.parametrize("method,path,body", [
    ("put", "/players/{player}", {"username": "Changed", "score": 20}),
    ("patch", "/players/{player}", {"score": 20}),
    ("delete", "/players/{player}", None),
    ("post", "/players/{player}/scores", {"score": 20}),
    ("patch", "/scores/{score}", {"score": 20}),
    ("delete", "/scores/{score}", None),
])
def test_admin_can_manage_other_players(client, method, path, body):
    player = client.post("/players", json={"username": "Owned"}).json()["id"]
    score = client.get(f"/players/{player}/scores").json()[0]["id"]
    authenticate(client, "Administrator")
    url = path.format(player=player, score=score)
    assert client.request(method, url, json=body).status_code == 403
    with client.app.state.session_factory() as session:
        set_admin(session, "Administrator")
    assert client.request(method, url, json=body).status_code in (200, 201, 204)


def test_admin_revocation_and_no_self_promotion(client):
    player = client.post("/players", json={"username": "Owned"}).json()["id"]
    authenticate(client, "Administrator")
    with client.app.state.session_factory() as session:
        set_admin(session, "Administrator")
        set_admin(session, "Administrator", False)
    assert client.patch(f"/players/{player}", json={"score": 20}).status_code == 403
    assert client.post("/auth/register", json={"username": "Intruder", "password": "Testpassword123", "is_admin": True}).status_code == 422
