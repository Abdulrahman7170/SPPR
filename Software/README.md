# SPPR Coin Collector – Backend (FastAPI)

De API tussen de Unreal-game (Jarno) en de Vue-website (Jens & Abdulrahman).
Slaat spelers, scores, coins, gekochte upgrades en personages op, en start potjes vanaf de website.

**Hoe alles aan elkaar knoopt, per teamlid: [docs/KOPPELING.md](docs/KOPPELING.md)**

## Starten

```powershell
python -m venv .venv
.venv\Scripts\Activate.ps1
pip install -r requirements.txt
uvicorn app.main:app --reload
```

- API: http://localhost:8000
- Interactieve documentatie (alles uitproberen in de browser): http://localhost:8000/docs
- De database (`sppr.db`, SQLite) en de shop-items worden bij de eerste start vanzelf gemaakt.
- Tests: `pytest`
- Database-structuur veranderd na een update? Verwijder `sppr.db`, dan wordt hij opnieuw gemaakt.

> Zet de projectmap op een kort pad (bv. `C:\dev\sppr-api`). Op heel lange Windows-paden kan SQLAlchemy niet laden.

## Mappen

| Map | Wat |
|---|---|
| `app/` | De API zelf (`routers/` = endpoints, `models.py` = database, `seed.py` = shop-items + effecten) |
| `clients/vue/api.js` | Kant-en-klare functies voor de Vue-website |
| `tools/register-protocol.ps1` | Laat `coincollector://` links de game openen |
| `docs/KOPPELING.md` | Uitleg voor game en website |
| `tests/` | Automatische tests |

## Endpoints

Ingelogd = header `Authorization: Bearer <access_token>`. Game = header `X-Game-Token: <game_token>`.

| Trello-kaart | Methode + pad | Wie mag |
|---|---|---|
| Account aanmaken | `POST /auth/register` `{username, email, password}` | iedereen |
| Inloggen | `POST /auth/login` `{username, password}` (username mag ook e-mail zijn) | iedereen |
| Uitloggen | `POST /auth/logout` | ingelogd |
| Spelersgegevens / My account | `GET /players/me`, `PATCH /players/me` `{email?, password?, current_password?}` | ingelogd |
| Dashboard | `GET /players/me/dashboard` | ingelogd |
| Eerdere scores | `GET /players/me/scores?limit=20&offset=0` | ingelogd |
| Coins | `GET /players/me/coins`, `GET /players/me/coins/history` | ingelogd |
| My upgrades | `GET /players/me/upgrades` | ingelogd |
| Personage kiezen | `GET /players/me/characters`, `PUT /players/me/character` `{code}` | ingelogd |
| Ranglijst | `GET /scores/leaderboard?limit=10&level=1` | iedereen |
| Profiel andere speler | `GET /players/{id}`, `GET /players/{id}/scores` | iedereen |
| Coinshop | `GET /shop/upgrades?category=boost\|perk\|character` | iedereen |
| Add-ons kopen | `POST /shop/upgrades/{code}/buy` `{quantity}` | ingelogd |
| Game starten vanaf website | `POST /game/sessions` `{use_upgrades: ["magnet"]}` | ingelogd |
| Website: is het potje klaar? | `GET /game/sessions/{id}` | ingelogd |
| Game: code intypen | `POST /game/join` `{code}` | iedereen |
| Add-ons terugsturen naar spel | `GET /game/session` | game |
| Unreal stuurt eindscore | `POST /game/session/finish` `{score, coins_collected, golden_coins_collected, duration_seconds, level}` | game |

## Afspraken

- `score` rekent de game zelf uit (gouden munt = 10 punten). `coins_collected` = alle munten (ook gouden) en gaat op het saldo voor de shop.
- Boosts en perks gaan 1 omlaag in voorraad zodra een potje start. Personages zijn permanent.
- Een game-sessie accepteert één eindscore en verloopt na 2 uur. De code van 6 tekens werkt één keer.
- Foutmeldingen staan in `detail` (Nederlands). 401 niet ingelogd, 402 niet genoeg coins, 403 niet gekocht, 409 al in gebruik of al afgerond.

### Instellingen (omgevingsvariabelen, optioneel)

| Variabele | Standaard | Wat |
|---|---|---|
| `DATABASE_URL` | `sqlite:///./sppr.db` | Andere database, bv. MySQL |
| `CORS_ORIGINS` | `http://localhost:5173,http://localhost:8080` | Adressen van de Vue-site |
| `ACCESS_TOKEN_HOURS` | `168` | Hoe lang je ingelogd blijft |
| `GAME_SESSION_MINUTES` | `120` | Hoe lang een gestart potje geldig is |
| `GAME_PROTOCOL` | `coincollector` | Naam van de link die de game opent |
