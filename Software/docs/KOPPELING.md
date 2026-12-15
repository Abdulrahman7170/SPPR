# Koppeling: game ↔ API ↔ website

Hoe de onderdelen van het SPPR-bord op elkaar aansluiten, per teamlid.
**De API staat online: https://sppr-api.onrender.com** (alle velden en voorbeelden: https://sppr-api.onrender.com/docs).
Game en website gebruiken allebei dit adres, dus iedereen ziet dezelfde spelers, scores en coins.
Lokaal testen kan met `http://localhost:8000` (zie `Software/README.md`).

## Overzicht per Trello-kaart

| Trello-kaart | Wie | Wat gebruikt de API |
|---|---|---|
| Gebruikers kunnen een account aanmaken en inloggen / Usersystem | Jens, Abdulrahman | `register`, `login`, `logout` in `Full-stack/coin-collector-website/src/api.js` |
| My account | Jens, Abdulrahman | `getMe`, `updateMe` |
| Dashboard | Jens, Abdulrahman | `getDashboard` (alles in één request) |
| Coinshop / Add ons kopen met munten | Jens, Abdulrahman | `getShop`, `buyUpgrade` |
| My upgrades | Jens, Abdulrahman | `getMyUpgrades` |
| Ranglijst / eerdere scores | Jens, Abdulrahman | `getLeaderboard`, `getMyScores` |
| Game starten vanuit de website | iedereen | `startGame` → `coincollector://` link of code van 6 tekens |
| Vue haalt de score op en toont deze | Jens, Abdulrahman | `getGameStatus(session_id)` in `PlayGame.vue` |
| Add ons terugsturen naar spel | Jarno | `GET /game/session` → `character` + `upgrades[].effect` |
| Boost en powerups / Perks | Jarno | upgrades met `category` = `boost` / `perk`, waarden in `effect` |
| De speler kan een ander personage kiezen | Jarno + website | `getCharacters`, `selectCharacter`; game leest `character` |
| Unreal verstuurt de eindscore naar FastAPI | Jarno | `POST /game/session/finish` |
| Gouden munten (10 punten) / timer 60 s | Jarno | game rekent `score` zelf uit, stuurt `golden_coins_collected` en `duration_seconds` mee |
| Meerdere levels | Jarno | `level` meesturen; ranglijst per level met `?level=2` |

## Spelen op Windows

1. Dubbelklik in de projectmap op **Start-Coin-Collector.cmd**. Houd het venster open. De eerste keer bouwt het script de arena met de geïnstalleerde Unreal Editor en registreert het de startlink voor je eigen Windows-account.
2. Log in op de website. Koop zo nodig items in **Coin Shop** en kies je personage in **My Upgrades**.
3. Ga naar **My Account**, vink eventueel boosts aan en klik op **Speel**. De API haalt van elke gekozen boost één exemplaar uit je voorraad zodra de sessie is gemaakt. Personages blijven behouden.
4. Sta toe dat de browser Coin Collector opent. Opent de game niet, start dan **Game/Start-Game.cmd** en voer de spelcode van zes tekens in. Gebruik de code alleen als de startlink niet werkte. Ze vervangt het token van de startlink. Start geen tweede potje om een boost opnieuw te proberen.
5. Beweeg met **WASD** of de pijltjestoetsen en spring met de spatiebalk. Na 60 seconden plus eventuele extra tijd stuurt Unreal de score, het aantal munten inclusief goud, het aantal gouden munten, het level en de speelduur op. Goud geeft 10 punten. Dubbele munten verhogen het saldo, zonder extra score.
6. Laat de game open tot de bevestiging verschijnt. De website controleert de status elke drie seconden. Opnieuw versturen na een verbroken verbinding kan met dezelfde sessie. Bij een al afgerond potje staat de uitslag op de website.

**Oefenen zonder account** gebruikt geen sessie en bewaart geen score. Als de site al draait, open dan [My Account](http://localhost:5173/my-account). De gedeelde API kan bij de eerste aanvraag even nodig hebben om op te starten.

## Pakket voor Jarno

Download [SPPR-voor-Jarno.zip](../../Game/SPPR-voor-Jarno.zip) uit `Game`. Start de versie uit de uitgepakte ZIP. In `Game/Jarno` staan de losse bronbestanden voor het maken van het pakket.

Pak de ZIP uit op de Windows-pc waar de originele game draait. Sluit Unreal, dubbelklik op **START HIER.cmd** en kies het bestaande `.uproject`. De starter maakt een lokale kopie van `Content` en `Config`, bouwt de meegeleverde C++-module en test een ronde met een tijdelijke lokale testserver. Dit vereist Unreal 5.8 met de meegeleverde Python, de C++-tools van Visual Studio en de Windows SDK. De starter installeert niets.

Na de proefronde staat een deelbaar verslag in `UITSLAG.txt`. Pas na succes koppelt de starter de startlink van het huidige Windows-account aan de speelkopie en opent de website. Test daarna handmatig de bediening, het oppakken van een munt en het verschijnen van de eindscore op de website. Deze ronde gebruikt de gedeelde online API. De proefronde controleert alleen de spelkoppeling met een nagebootste API en kan ook met nul munten slagen.

Bij dezelfde invoer gebruikt de starter de bestaande speelkopie. Sleep de `.uproject` op **START HIER.cmd** voor een nieuwe test. Speelkopieën staan onder `%LOCALAPPDATA%\SPPR\J5.8`. Houd per kopie rekening met de omvang van de assets en enkele GB aan lokale buildbestanden.

Bouw voor een nieuwe ZIP eerst de Vue-website tegen de gedeelde API met `npm run build` in `Full-stack/coin-collector-website`. Voer daarna vanuit de hoofdmap `python Game/Jarno/pakket.py SPPR-voor-Jarno.zip` uit met een nieuwe bestandsnaam. Het pakket bevat de gebouwde website en broncode. De originele assets en Config blijven buiten de ZIP.

## Welke versie van de game draait er?

**De aparte arena** gebruikt de C++-module uit `Game/MyProject/Source` met `/Engine/Maps/Entry`. Ze bevat een eigen speelveld, munten en personages. Het bouwscript kopieert de broncode naar `%LOCALAPPDATA%\SPPR\Arena-<versie>\MyProject`. Het schrijft niet in de oorspronkelijke levels. Benodigd zijn Node.js, Unreal Engine 5.5 t/m 5.8 met de C++-toolchain van Visual Studio en de Windows SDK. De arena is getest met UE 5.5.4. Voer na het wijzigen van de C++-code opnieuw de build uit met de game gesloten. Gebruik hiervoor dit commando vanuit de projectmap.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\Game\Build-Arena.ps1 -Register
```

**Het originele project** staat in `Game/MyProject/MyProject.uproject` en gebruikt Unreal Engine 5.8. Gebruik op een pc met de volledige `Content`-map en de bijbehorende `Config` de knop **Game/Koppel-Origineel.cmd**. Sluit eerst Unreal. Het script controleert de versie, de belangrijkste Blueprints en de World Partition-actors. Pas na een geslaagde build wijst het de Windows-startlink naar het originele project. Met `Game/Start-Game.cmd` kun je daarna ook handmatig een spelcode invoeren.

De module opent na het koppelen vanuit `MainMenu` de map `Main`. Het oorspronkelijke menu blijft bereikbaar voor offline spel. De online ronde gebruikt één timer en leest `CoinValue` van `BP_Coin`. Een waarde van 10, de tag `Golden` of de klasse `BP_GoldenCoin` markeert goud. De spawner blijft staan. De magneet en het oprapen via de Blueprint werken de score van het personage bij. De timer, finish en doodstriggers kunnen het potje afronden. De eerste afronding verstuurt de gespeelde tijd en de eindscore.

De materiaalvarianten voor `robot` en `golden_skin` gebruiken een blauwe of gouden metaalkleur op de bestaande Manny- en Quinn-materialen met de parameter `Paint Tint`. Een personage met andere materialen behoudt zijn eigen uiterlijk. Controleer de kleuren en de triggers in het oorspronkelijke 5.8-level.

Voor een controle zonder te bouwen of te registreren kun je vanuit de projectmap dit commando gebruiken.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\Game\Build-Origineel.ps1 -CheckOnly
```

Voor het originele level heb je de volledige lokale `Content`-map nodig, inclusief `__ExternalActors__`. Git negeert de `.uasset`-bestanden. `BP/WBP_Timer.uasset` is alleen een verwijzing. Het timerbestand zelf staat in `UI/WBP_Timer.uasset`. Controleer ook `UI/WBP_MainMenu.uasset`, `ThirdPerson/Blueprints` en de mesh voor de munt onder `Fab`.

Voor een bestaande Windows-build met deze module kun je de startlink ook naar de verpakte game laten wijzen.

```powershell
powershell -ExecutionPolicy Bypass -File .\Software\tools\register-protocol.ps1 -GameExe "C:\Games\CoinCollector\MyProject.exe"
```

## Hoe de koppeling werkt

| Stap | API |
|---|---|
| Vue vraagt na inloggen een potje aan | `POST /game/sessions` met `use_upgrades` en het accounttoken |
| Windows opent de link | De launcher controleert `coincollector://start?token=…` en geeft het speltoken aan Unreal via `SPPR_GAME_TOKEN` |
| Unreal controleert het potje | `GET /game/session` met header `X-Game-Token` |
| Handmatige ingang | `POST /game/join` met `code` geeft een nieuw speltoken en alle sessiegegevens |
| Unreal verstuurt het resultaat | `POST /game/session/finish` met header `X-Game-Token` |
| Vue haalt de uitslag op | `GET /game/sessions/{id}` met het accounttoken |

De native module voert dit zelf uit. Gebruik de Blueprint-acties `Join With Code`, `Join From Launch Link` en `Send Score` alleen voor een eigen vervangende spelstroom. Dubbel aanroepen kan de score blokkeren. In `Get Loadout` staan de speler, het personage, upgrades en effecten. De native timer houdt per boost de eigen werkingsduur aan.

## Lokaal ontwikkelen en testen

Standaard gebruiken website en launcher de gedeelde Render-API. Voor een eigen database start je `Software/Start-API.cmd`, zet je `VITE_API_URL=http://127.0.0.1:8000` in `Full-stack/coin-collector-website/.env.local` en voeg je `-ApiUrl http://127.0.0.1:8000` toe aan het registratiecommando. Herstart de website. Voor rechtstreeks starten uit de editor kun je `SPPR_API_URL` als omgevingsvariabele instellen. Verwijder de lokale override en registreer opnieuw zonder `-ApiUrl` om terug te gaan naar de gedeelde API.

Voor de automatische test heb je een gebouwde arena en de Python-omgeving van `Software` nodig. De test start een tijdelijke FastAPI-server met SQLite, koopt een robot en drie boosts en draait een versneld potje in Unreal zonder beeldscherm. Hij vergelijkt score, saldo en speelduur met de gegevens van het account.

```powershell
.\Software\.venv\Scripts\python.exe .\Software\tools\test_unreal.py "C:\Program Files\Epic Games\UE_5.5\Engine\Binaries\Win64\UnrealEditor.exe" "$env:LOCALAPPDATA\SPPR\Arena-5.5\MyProject\MyProject.uproject"
```
