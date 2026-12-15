# Bouw de originele game en koppel coincollector:// pas na een geslaagde build.
param(
    [string]$EngineRoot,
    [string]$ApiUrl = 'https://sppr-api.onrender.com',
    [switch]$CheckOnly,
    [switch]$SkipRegistration,
    [string]$ProjectDir = (Join-Path $PSScriptRoot 'MyProject')
)
$ErrorActionPreference = 'Stop'
$game = $ProjectDir
$project = Join-Path $game 'MyProject.uproject'
$required = (Get-Content -LiteralPath "$PSScriptRoot\MyProject\MyProject.uproject" -Raw | ConvertFrom-Json).EngineAssociation
if (!$EngineRoot) {
    $key = Get-Item -LiteralPath "HKLM:\SOFTWARE\EpicGames\Unreal Engine\$required" -ErrorAction SilentlyContinue
    if ($key) { $EngineRoot = $key.GetValue('InstalledDirectory') }
}
if (!$EngineRoot) {
    throw "Unreal Engine $required is niet gevonden. Gebruik een pc met deze versie of geef de installatiemap op met -EngineRoot."
}

$engine = Join-Path $EngineRoot 'Engine'
$version = Get-Content -LiteralPath "$engine\Build\Build.version" -Raw | ConvertFrom-Json
$actual = "$($version.MajorVersion).$($version.MinorVersion)"
if ($actual -ne $required) {
    throw "Het originele project vereist Unreal Engine $required. Je hebt $actual geselecteerd."
}
$build = Join-Path $engine 'Build\BatchFiles\Build.bat'
$editor = Join-Path $engine 'Binaries\Win64\UnrealEditor.exe'
foreach ($file in $build, $editor) {
    if (!(Test-Path -LiteralPath $file -PathType Leaf)) { throw "Bestand ontbreekt in de Unreal-installatie: $file" }
}

$config = Join-Path $game 'Config\DefaultEngine.ini'
if (!(Test-Path -LiteralPath $config -PathType Leaf)) {
    throw "Kopieer ook de map Config van je Unreal-project. Dit bestand ontbreekt: $config"
}
if (!(Select-String -LiteralPath $config -Pattern '^\s*GameDefaultMap\s*=\s*/Game/Maps/MainMenu(\.MainMenu)?\s*$' -Quiet)) {
    Write-Warning 'Controleer in Project Settings > Maps & Modes of Game Default Map op MainMenu staat voor het invoeren van spelcodes.'
}
$content = Join-Path $game 'Content'
$assets = @(
    'Maps\MainMenu.umap', 'Maps\Main.umap', 'Maps\Settings.umap',
    'UI\WBP_MainMenu.uasset', 'UI\WBP_Timer.uasset', 'BP\BP_Coin.uasset', 'BP\BP_CoinSpawner.uasset',
    'ThirdPerson\Blueprints\BP_ThirdPersonCharacter.uasset',
    'ThirdPerson\Blueprints\BP_ThirdPersonGameMode.uasset'
)
$missing = @($assets | Where-Object {
    $item = Get-Item -LiteralPath "$content\$_" -ErrorAction SilentlyContinue
    !$item -or $item.PSIsContainer -or $item.Length -lt 256
})
if (!(Get-ChildItem -LiteralPath "$content\__ExternalActors__\Maps\Main" -Recurse -Filter '*.uasset' -File -ErrorAction SilentlyContinue | Where-Object { $_.Length -ge 256 } | Select-Object -First 1)) {
    $missing += '__ExternalActors__\Maps\Main'
}
if ($missing.Count) {
    throw "Deze onderdelen van Content ontbreken of zijn onvolledig: $($missing -join ', ')"
}
if ($CheckOnly) {
    Write-Host "Unreal Engine $actual en de benodigde projectbestanden zijn aanwezig."
    return
}

if (!(Test-Path -LiteralPath $project -PathType Leaf)) { throw 'De C++-projectkopie ontbreekt.' }
& $build MyProjectEditor Win64 Development "-Project=$project" -WaitMutex -NoHotReloadFromIDE -MaxParallelActions=5
if ($LASTEXITCODE -ne 0) { throw 'De build is mislukt. De bestaande spelkoppeling is ongewijzigd.' }
if ($SkipRegistration) { return }
& "$PSScriptRoot\..\Software\tools\register-protocol.ps1" -GameExe $editor -Project $project -ApiUrl $ApiUrl
Write-Host "De website opent nu het originele project $project."
