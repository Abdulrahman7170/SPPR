# SPPR Coin Collector – Backend (FastAPI)

De API tussen de Unreal-game (Jarno) en de Vue-website (Jens & Abdulrahman).
Slaat spelers, scores, coins, gekochte upgrades en personages op, en start potjes vanaf de website.

**Hoe alles aan elkaar knoopt, per teamlid: [docs/KOPPELING.md](docs/KOPPELING.md)**

## Spelen met Unreal

Dubbelklik in de projectmap op [Start-Coin-Collector.cmd](../Start-Coin-Collector.cmd). Log in en kies **My Account → Speel**. De website toont ook een spelcode voor [handmatig starten](../Game/Start-Game.cmd).

Op een pc zonder de originele Unreal-assets gebruikt de launcher een aparte arena met dezelfde C++-module. De [handleiding](docs/KOPPELING.md) beschrijft de installatie, het oorspronkelijke 5.8-project en de test met een tijdelijke database. Gebruik voor de lokale API SQLite 3.35 of hoger. De online API gebruikt PostgreSQL.

## Online (voor het hele team) ✅

De API draait online met één gedeelde database. **Game en website gebruiken dit adres** (`clients/vue/api.js` staat er standaard op):

- API: **https://sppr-api.onrender.com**
- Alles uitproberen: **https://sppr-api.onrender.com/docs**

Goed om te weten:

- Gratis versie: na 15 minuten niks doen valt hij in slaap. Het eerste verzoek daarna duurt ~30-50 seconden, daarna is hij snel.
- Elke merge naar `main` zet de nieuwe versie vanzelf online (Render, `render.yaml` in de hoofdmap).
- De database staat bij Neon (PostgreSQL). De link staat als `DATABASE_URL` bij Render > sppr-api > Environment, niet in git.
- Beheer (Render/Neon-accounts): Koen.

Zelf lokaal een API draaien (bv. om endpoints te bouwen) kan nog steeds, zie hieronder. Laat de website dan naar je eigen API wijzen met
`Full-stack/coin-collector-website/.env.local`: `VITE_API_URL=http://localhost:8000`.

## Starten

Dubbelklik op **`Start-API.cmd`**. De eerste keer maakt hij zelf `.venv` aan en installeert hij alles.

Of handmatig:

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

## De database (`sppr.db`)

**`sppr.db` staat bewust niet op GitHub** (`*.db` staat in `.gitignore`):

- De API maakt hem bij de eerste start vanzelf aan, met de shop-items erin. Je hebt dus geen bestand van iemand anders nodig.
- Een database kan git niet samenvoegen: als iedereen hem commit, krijg je bij elke pull conflicten.
- Er staan wachtwoord-hashes en login-tokens in. Die horen niet online.

**Gevolg: iedereen heeft zijn eigen database.** Een account, score of coins die jij aanmaakt, bestaat niet bij een teamgenoot. Voor bouwen en testen is dat het handigst: je kunt niets van een ander kapotmaken.

### Met het hele team één database gebruiken

Wil je dezelfde accounts en scores zien (bv. om samen te testen of bij de presentatie)? Laat dan **één pc** de API draaien en verbind de rest daarmee:

1. Op de pc met de API: dubbelklik op **`Start-API-Gedeeld.cmd`**. Hij laat het IP-adres van die pc zien (bv. `192.168.1.23`).
   Vraagt Windows of Python toegang tot het netwerk mag? Kies **Toestaan** (privénetwerk).
2. Website (op elke andere pc): zet in `Full-stack/coin-collector-website/.env`:
   ```
   VITE_API_URL=http://192.168.1.23:8000
   ```
   en herstart `npm run dev`.
3. Game: gebruik `http://192.168.1.23:8000` in plaats van `http://localhost:8000`.
4. Docs openen vanaf een andere pc: `http://192.168.1.23:8000/docs`.

Alle pc's moeten op hetzelfde netwerk zitten (bv. hetzelfde wifi). Op schoolwifi kan dit geblokkeerd zijn; gebruik dan een hotspot of laat alles op één pc draaien.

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
| Spelersgegevens / My account | `GET /players/me`, `PATCH /players/me` `{username?, email?, password?, current_password?}` | ingelogd |
| Dashboard | `GET /players/me/dashboard` | ingelogd |
| Eerdere scores | `GET /players/me/scores?limit=20&offset=0` | ingelogd |
| Coins | `GET /players/me/coins`, `GET /players/me/coins/history` | ingelogd |
| My upgrades | `GET /players/me/upgrades` | ingelogd |
| Personage kiezen | `GET /players/me/characters`, `PUT /players/me/character` `{code}` | ingelogd |
| Ranglijst | `GET /scores/leaderboard?limit=10&level=1` | iedereen |
| Overzicht alle spelers | `GET /players` | iedereen |
| Totalen (spelers, potjes, coins, hoogste score) | `GET /players/stats` | iedereen |
| Profiel andere speler | `GET /players/{id}`, `GET /players/{id}/scores` | iedereen |
| Coinshop | `GET /shop/upgrades?category=boost\|perk\|character` | iedereen |
| Add-ons kopen | `POST /shop/upgrades/{code}/buy` `{quantity}` | ingelogd |
| Game starten vanaf website | `POST /game/sessions` `{use_upgrades: ["magnet"]}` | ingelogd |
| Website: is het potje klaar? | `GET /game/sessions/{id}` | ingelogd |
| Game: code intypen | `POST /game/join` `{code}` | iedereen |
| Add-ons terugsturen naar spel | `GET /game/session` | game |
| Unreal stuurt eindscore | `POST /game/session/finish` `{score, coins_collected, golden_coins_collected, duration_seconds, level}` | game |

## Toevoegen, aanpassen en verwijderen

Alles staat in de database (`sppr.db`) en is via de API te beheren.

### Wat elke speler zelf mag

Onder **Mijn account → Spelersnaam → Wijzigen** kun je je gebruikersnaam aanpassen.
De website stuurt bijvoorbeeld `{"username": "Speler_12"}` naar `PATCH /players/me`.
Gebruik 3 tot 32 tekens uit `A-Z`, `a-z`, `0-9`, `_`, `.` en `-`. Ook een wijziging van alleen de hoofdletters is mogelijk.
Bij een bezette of gereserveerde naam geeft de API status 409. Je blijft ingelogd en behoudt je scores, coins en upgrades.

| Wat | Methode + pad |
|---|---|
| Eigen account verwijderen (met alle scores, coins en upgrades) | `DELETE /players/me` |
| Eigen score verwijderen | `DELETE /players/me/scores/{score_id}` |
| Upgrade uit eigen voorraad verwijderen (geen coins terug) | `DELETE /players/me/upgrades/{code}` |

### Beheer (alleen admins)

**Online** krijgen bestaande accounts uit `ADMIN_USERNAMES` bij het inloggen beheerdersrechten.
Voeg alleen de naam van een bestaand teamaccount toe onder Render → sppr-api → Environment.
Namen op die lijst blijven na een naamswijziging gereserveerd. Nieuwe accounts en gewone spelers kunnen ze niet overnemen.
Een admin kan ook anderen admin maken via `PATCH /admin/players/{id}` met `{"is_admin": true}`.

**Lokaal** (eigen `sppr.db`), de persoon moet al een account hebben:

```powershell
Software\Maak-Admin.cmd koen
```

`Maak-Admin.cmd koen --remove` haalt de rechten weg, `Maak-Admin.cmd --list` toont alle admins.
Een admin kan daarna andere spelers admin maken via `PATCH /admin/players/{id}` met `{"is_admin": true}`.

| Wat | Methode + pad |
|---|---|
| Alle shop-items (ook verborgen) | `GET /admin/upgrades` |
| Shop-item **toevoegen** | `POST /admin/upgrades` `{code, name, price, description?, category?, effect?, consumable?, max_quantity?}` |
| Shop-item **aanpassen** (prijs, naam, effect, terug in shop met `active: true`) | `PATCH /admin/upgrades/{code}` |
| Shop-item uit de shop halen (spelers houden het) | `DELETE /admin/upgrades/{code}` |
| Shop-item helemaal **verwijderen** (ook bij spelers) | `DELETE /admin/upgrades/{code}?permanent=true` |
| Alle spelers (met e-mail, coins, admin) | `GET /admin/players` |
| Speler aanpassen (naam, e-mail, admin) | `PATCH /admin/players/{id}` |
| Speler **verwijderen** | `DELETE /admin/players/{id}` |
| Coins geven of afpakken | `POST /admin/players/{id}/coins` `{amount: 100}` of `{amount: -50}` |
| Upgrade geven / bekijken / weghalen | `POST` / `GET /admin/players/{id}/upgrades`, `DELETE /admin/players/{id}/upgrades/{code}` |
| Score **toevoegen** (testen zonder game) | `POST /admin/players/{id}/scores` `{score, coins_collected?, level?, add_coins_to_balance?}` |
| Score **verwijderen** | `DELETE /admin/scores/{score_id}` |

In `clients/vue/api.js` zitten deze als `deleteMyAccount()`, `deleteMyScore(id)`, `deleteMyUpgrade(code)` en `admin.createUpgrade(...)`, `admin.deletePlayer(id)`, enz.

Snel uitproberen: log in via `/docs` (knop **Authorize**) met een admin-account; alle beheer-endpoints staan onder **Beheer (admin)**.

> Na een update van de API hoef je `sppr.db` niet te verwijderen: nieuwe kolommen worden bij het starten vanzelf toegevoegd.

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
