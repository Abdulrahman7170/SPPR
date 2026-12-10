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

> **Let op: het Unreal-project komt nu niet op GitHub.** In de `.gitignore` in de hoofdmap van de repo staat de regel `/Game/`,
> waardoor alles in de map `Game` wordt overgeslagen. Wil je de game via GitHub delen, haal die regel dan weg.
> `Binaries/`, `Intermediate/`, `Saved/` en `DerivedDataCache/` blijven overgeslagen. Bestanden boven 100 MB
> weigert GitHub; gebruik daarvoor Git LFS (`git lfs track "*.uasset" "*.umap"`).

### 1. Token ophalen bij het opstarten

Via de website start Windows de game als:
`CoinCollector.exe "coincollector://start?token=XYZ"`

- **Blueprint:** `Get Command Line` → `Split String` op `token=` → rechterdeel tot de eerste `"` of spatie.
- **C++** (bv. in je GameInstance `Init()`):

```cpp
FString Cmd = FCommandLine::Get();
FString Token;
int32 Idx = Cmd.Find(TEXT("token="));
if (Idx != INDEX_NONE)
{
    Token = Cmd.Mid(Idx + 6);
    int32 End;
    if (Token.FindChar(TEXT('"'), End) || Token.FindChar(TEXT(' '), End) || Token.FindChar(TEXT('&'), End))
        Token = Token.Left(End);
}
```

Geen token (bv. gestart in de editor)? Toon dan een invoerveld voor de code van 6 tekens en doe:

```
POST /game/join        Body: {"code": "ABC123"}
→ {"game_token": "...", "username": "koen", "character": "robot", "upgrades": [...], ...}
```

Voor testen in de editor kun je ook in https://sppr-api.onrender.com/docs een sessie starten en de `join_code` gebruiken.

### 2. Speler, personage en add-ons ophalen

```
GET /game/session
Header: X-Game-Token: <token>
```

```json
{
  "username": "koen",
  "character": "golden_skin",
  "loadout": ["magnet", "extra_time"],
  "upgrades": [
    {"code": "magnet", "category": "boost", "effect": {"radius": 500, "duration_seconds": 15}},
    {"code": "extra_time", "category": "boost", "effect": {"extra_seconds": 10}}
  ]
}
```

Alle codes en effecten staan in [`app/seed.py`](../app/seed.py). Pas die aan als de game andere waarden nodig heeft.
Personages: `default`, `golden_skin`, `robot`.

### 3. Eindscore insturen

```
POST /game/session/finish
Header: X-Game-Token: <token>
Header: Content-Type: application/json
Body: {"score": 230, "coins_collected": 41, "golden_coins_collected": 3, "duration_seconds": 60, "level": 1}
```

Antwoord: `{"coins_earned": 41, "coins_balance": 141, "new_highscore": true, ...}`, handig voor het eindscherm.
Een sessie accepteert maar één eindscore.

**C++-voorbeeld** (zet `"HTTP", "Json", "JsonUtilities"` in `PublicDependencyModuleNames` van je `.Build.cs`):

```cpp
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"

void UCoinGameInstance::SendFinalScore(int32 Score, int32 Coins, int32 GoldenCoins, int32 Level)
{
    auto Req = FHttpModule::Get().CreateRequest();
    Req->SetURL(TEXT("https://sppr-api.onrender.com/game/session/finish"));
    Req->SetVerb(TEXT("POST"));
    Req->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
    Req->SetHeader(TEXT("X-Game-Token"), GameToken);
    Req->SetContentAsString(FString::Printf(
        TEXT("{\"score\":%d,\"coins_collected\":%d,\"golden_coins_collected\":%d,\"duration_seconds\":60,\"level\":%d}"),
        Score, Coins, GoldenCoins, Level));
    Req->OnProcessRequestComplete().BindLambda([](FHttpRequestPtr, FHttpResponsePtr Res, bool bOk)
    {
        UE_LOG(LogTemp, Log, TEXT("Score verstuurd: %d %s"),
            Res.IsValid() ? Res->GetResponseCode() : 0, Res.IsValid() ? *Res->GetContentAsString() : TEXT(""));
    });
    Req->ProcessRequest();
}
```

Met Blueprints kan het ook met de gratis plugin **VaRest**: dezelfde URL, headers en body.

## Eenmalig per pc: game-link activeren

Op de pc waar de game staat:

```powershell
powershell -ExecutionPolicy Bypass -File tools\register-protocol.ps1 -GameExe "C:\pad\naar\CoinCollector.exe"
```

Daarna opent `coincollector://...` in de browser de game. Werkt dit niet, dan blijft de code van 6 tekens altijd werken.
