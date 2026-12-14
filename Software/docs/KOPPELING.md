# Koppeling: game ↔ API ↔ website

Hoe de onderdelen van het SPPR-bord op elkaar aansluiten, per teamlid.
**De API staat online: https://sppr-api.onrender.com** (alle velden en voorbeelden: https://sppr-api.onrender.com/docs).
Game en website gebruiken allebei dit adres, dus iedereen ziet dezelfde spelers, scores en coins.
Lokaal testen kan met `http://localhost:8000` (zie `Software/README.md`).

## Overzicht per Trello-kaart

| Trello-kaart | Wie | Wat gebruikt de API |
|---|---|---|
| Gebruikers kunnen een account aanmaken en inloggen / Usersystem | Jens, Abdulrahman | `register`, `login`, `logout` in `clients/vue/api.js` |
| My account | Jens, Abdulrahman | `getMe`, `updateMe` |
| Dashboard | Jens, Abdulrahman | `getDashboard` (alles in één request) |
| Coinshop / Add ons kopen met munten | Jens, Abdulrahman | `getShop`, `buyUpgrade` |
| My upgrades | Jens, Abdulrahman | `getMyUpgrades` |
| Ranglijst / eerdere scores | Jens, Abdulrahman | `getLeaderboard`, `getMyScores` |
| Game starten vanuit de website | iedereen | `startGame` → `coincollector://` link of code van 6 tekens |
| Vue haalt de score op en toont deze | Jens, Abdulrahman | `waitForGameResult(session_id)` |
| Add ons terugsturen naar spel | Jarno | `GET /game/session` → `character` + `upgrades[].effect` |
| Boost en powerups / Perks | Jarno | upgrades met `category` = `boost` / `perk`, waarden in `effect` |
| De speler kan een ander personage kiezen | Jarno + website | `getCharacters`, `selectCharacter`; game leest `character` |
| Unreal verstuurt de eindscore naar FastAPI | Jarno | `POST /game/session/finish` |
| Gouden munten (10 punten) / timer 60 s | Jarno | game rekent `score` zelf uit, stuurt `golden_coins_collected` en `duration_seconds` mee |
| Meerdere levels | Jarno | `level` meesturen; ranglijst per level met `?level=2` |

## Het volledige verloop

```
 Vue (ingelogd)                     API                               Unreal
 ───────────────                    ───                               ──────
 startGame(["magnet"]) ───POST /game/sessions──►  maakt sessie
                       ◄── session_id, join_code, launch_url
 window.location = launch_url  ───────────────────────────────────►  CoinCollector.exe "coincollector://start?token=XYZ"
 toont join_code als reserve                                          (of speler typt code → POST /game/join)
 waitForGameResult(session_id)      ◄──GET /game/session (X-Game-Token)──  wie speelt er, personage, boosts + effecten
   (pollt elke 3 s)                                                   ... 60 seconden spelen ...
                                    ◄──POST /game/session/finish────  score, coins, level
                                       slaat score + coins op
 toont score + nieuw saldo  ◄─ status "finished" + score
```

## Voor Jens & Abdulrahman (Vue)

De website koppelen jullie zelf aan de API. Dat is in een paar stappen gedaan:

1. Kopieer [`clients/vue/api.js`](../clients/vue/api.js) naar `Full-stack/coin-collector-website/src/api.js`.
   Daarin staan kant-en-klare functies voor alles: `register`, `login`, `logout`, `getMe`, `getShop`, `buyUpgrade`,
   `getMyUpgrades`, `getLeaderboard`, `getPlayers`, `getStats`, `startGame`, enz. Ze gebruiken standaard de online API.
2. Gebruik ze in een pagina, bv. inloggen:
   ```js
   import { login } from "@/api";
   await login(username.value, password.value);   // token wordt vanzelf onthouden
   ```
3. Wil je tegen een lokale API testen? Zet in `.env.local`: `VITE_API_URL=http://localhost:8000`.

Probeer een endpoint eerst uit op https://sppr-api.onrender.com/docs, dan weet je wat je terugkrijgt.

Zo werkt de Speel-knop:

```js
import { startGame, waitForGameResult } from "@/api";

async function play() {
  const session = await startGame(selectedBoosts);  // opent de game
  joinCode.value = session.join_code;                 // tonen: "Start de game niet? Typ code ABC123"
  const score = await waitForGameResult(session.session_id);
  lastScore.value = score;                            // { score, coins_collected, level, ... }
}
```

Foutmeldingen: `err.message` is een Nederlandse tekst van de API, `err.status` de code
(401 niet ingelogd, 402 niet genoeg coins, 403 personage niet gekocht, 409 al in gebruik).

## Voor Jarno (Unreal)

In het project zit een kant-en-klare koppeling: de **SPPR-module** (`Game/MyProject/Source/MyProject/Sppr*`).
Je hoeft niets van HTTP of JSON te weten: je gebruikt alleen Blueprint-blokken. Zoek in een Blueprint op **SPPR**.

### 0. Eenmalig: project openen

1. `git pull` en dubbelklik op `Game/MyProject/MyProject.uproject`.
2. Vraagt Unreal *"The following modules are missing or built with a different engine version... Rebuild?"* → **Yes**.
   Dit compileert de module (een paar minuten).
   Fout over Visual Studio? Installeer Visual Studio 2022 met de workload **Game development with C++**.

### 1. Speler koppelen: blok `Join With Code`

Maak een klein scherm (Widget Blueprint) met een tekstveld en een Start-knop. Bij **On Clicked** van de knop:

```
Get Text (tekstveld) → To String → [Join With Code]  Code
                                     ├─ Success → scherm weg (Remove from Parent), spelen
                                     │             Loadout: Username, Character, SpeedMultiplier, ...
                                     └─ Failed  → toon "Error" (bv. "Onbekende of verlopen code")
```

De code van 6 tekens krijg je op de website na **Speel**, of voor testen op https://sppr-api.onrender.com/docs
(**Authorize** → `POST /game/sessions` → `join_code`).

Gestart via de website-link (`coincollector://...`)? Gebruik dan eerst **`Join From Launch Link`** (bv. in de Level Blueprint bij BeginPlay):
Success = meteen spelen, Failed = geen link, toon het code-scherm.

### 2. Personage en boosts gebruiken: blok `Get Loadout`

Overal in de game: **Get Game Instance → Get Subsystem (Sppr Api Subsystem) → Get Loadout**, en dan **Break SpprLoadout**:

| Veld | Betekenis |
|---|---|
| `Username` | wie er speelt |
| `Character` | `default`, `golden_skin` of `robot` |
| `Upgrades` | codes van de meegenomen boosts |
| `SpeedMultiplier` / `JumpMultiplier` / `CoinMultiplier` | 1 = normaal, 1.5 = 50% meer |
| `ExtraSeconds` | extra tijd op de timer |
| `MagnetRadius` | 0 = geen magneet |
| `BoostDurationSeconds` | hoe lang de boosts werken |

Bijvoorbeeld: `Max Walk Speed` van je character × `SpeedMultiplier`.
`Is Joined` vertelt of de speler gekoppeld is. Codes en effecten staan in [`app/seed.py`](../app/seed.py).

### 3. Score versturen: blok `Send Score` (mag later)

Waar het potje eindigt (timer op 0, finish, game over):

```
[Send Score]  Score, Coins, Golden Coins, Level   (Duration Seconds: optioneel, onder het pijltje)
   ├─ Success → CoinsEarned, CoinsBalance, NewHighscore (handig voor het eindscherm)
   └─ Failed  → Error
```

Daarna staan de coins op het account en ziet de website de score. Een potje accepteert maar één score.

### API-adres

Standaard `https://sppr-api.onrender.com`. Lokaal testen: **Get Subsystem (Sppr Api Subsystem) → Set Base Url** = `http://localhost:8000`.

<details><summary>Zonder de module (zelf HTTP-verzoeken doen)</summary>

```
POST /game/join              Body: {"code": "ABC123"}          → game_token + loadout
GET  /game/session           Header: X-Game-Token: <token>     → loadout
POST /game/session/finish    Header: X-Game-Token: <token>
                             Body: {"score": 230, "coins_collected": 41, "golden_coins_collected": 3, "level": 1}
```

</details>

## Eenmalig per pc: game-link activeren

Op de pc waar de game staat:

```powershell
powershell -ExecutionPolicy Bypass -File tools\register-protocol.ps1 -GameExe "C:\pad\naar\CoinCollector.exe"
```

Daarna opent `coincollector://...` in de browser de game. Werkt dit niet, dan blijft de code van 6 tekens altijd werken.
