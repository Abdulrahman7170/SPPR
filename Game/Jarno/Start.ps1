param(
    [string]$ChosenProject = '',
    [string]$EngineRoot,
    [switch]$TestOnly
)

$ErrorActionPreference = 'Stop'
$game = Split-Path -Parent $PSScriptRoot
$bundle = Split-Path -Parent $game
$template = Join-Path $game 'MyProject'
$version = (Get-Content -LiteralPath "$template\MyProject.uproject" -Raw | ConvertFrom-Json).EngineAssociation
$cache = Join-Path $env:LOCALAPPDATA "SPPR\J$version"
$lastSelection = Join-Path $cache 'keuze.txt'
$report = if ((Split-Path -Leaf $bundle) -eq 'Bestanden') {
    Join-Path (Split-Path -Parent $bundle) 'UITSLAG.txt'
} else {
    Join-Path $env:TEMP 'SPPR-UITSLAG.txt'
}
$build = Join-Path $game 'Build-Origineel.ps1'
$forced = [bool]$ChosenProject
$step = 'Voorbereiding'

function Write-ResultLine([string]$message) {
    Write-Host $message
    [System.IO.File]::AppendAllText($report, $message + [Environment]::NewLine)
}

try {
    [System.IO.File]::WriteAllText($report, "Coin Collector - $(Get-Date -Format 'dd-MM-yyyy HH:mm') - UE $version" + [Environment]::NewLine)
    $step = 'Unreal-installatie'
    if (!$EngineRoot) {
        $key = Get-Item -LiteralPath "HKLM:\SOFTWARE\EpicGames\Unreal Engine\$version" -ErrorAction SilentlyContinue
        if ($key) { $EngineRoot = $key.GetValue('InstalledDirectory') }
    }
    if (!$EngineRoot) {
        $installs = "$env:ProgramData\Epic\UnrealEngineLauncher\LauncherInstalled.dat"
        if (Test-Path -LiteralPath $installs) {
            $entries = (Get-Content -LiteralPath $installs -Raw | ConvertFrom-Json).InstallationList
            $EngineRoot = ($entries | Where-Object { $_.AppName -eq "UE_$version" } | Select-Object -First 1).InstallLocation
        }
    }
    if (!$EngineRoot) { throw "Unreal $version is niet gevonden. Gebruik de pc waarop je dit project bewerkt." }
    $editor = Join-Path $EngineRoot 'Engine\Binaries\Win64\UnrealEditor.exe'
    $python = Join-Path $EngineRoot 'Engine\Binaries\ThirdParty\Python3\Win64\python.exe'
    if (!(Test-Path -LiteralPath $python -PathType Leaf)) { throw 'De Python-installatie van Unreal ontbreekt.' }

    $step = 'Projectkeuze'
    if (!$ChosenProject -and (Test-Path -LiteralPath $lastSelection)) {
        $previous = [System.IO.File]::ReadAllText($lastSelection)
        if ($previous -and (Test-Path -LiteralPath $previous -PathType Leaf)) { $ChosenProject = $previous }
    }
    if (!$ChosenProject) {
        Add-Type -AssemblyName System.Windows.Forms
        $picker = New-Object System.Windows.Forms.OpenFileDialog
        $picker.Title = "Kies het bestaande Coin Collector-project voor Unreal $version"
        $picker.Filter = 'Unreal-project (*.uproject)|*.uproject'
        $defaultFolder = Join-Path ([Environment]::GetFolderPath('MyDocuments')) 'Unreal Projects'
        if (Test-Path -LiteralPath $defaultFolder) { $picker.InitialDirectory = $defaultFolder }
        try {
            if ($picker.ShowDialog() -ne 'OK') { Write-ResultLine 'Geannuleerd. Geen koppeling gewijzigd.'; exit 0 }
            $ChosenProject = $picker.FileName
        } finally { $picker.Dispose() }
    }
    $chosen = Get-Item -LiteralPath $ChosenProject
    if ($chosen.Extension -ne '.uproject') { throw 'Kies het .uproject-bestand.' }

    $step = 'Projectbestanden'
    Write-Host '[1/4] Unreal en de levelbestanden controleren...'
    & $build -EngineRoot $EngineRoot -ProjectDir $chosen.DirectoryName -CheckOnly
    if (!$?) { throw 'Controleer de ontbrekende onderdelen hierboven.' }
    Write-ResultLine 'Installatie en vereiste spelbestanden aanwezig.'

    $step = 'Speelkopie'
    Write-Host '[2/4] Aparte speelkopie voorbereiden. De eerste keer kan dit even duren...'
    $id = & $python -I "$PSScriptRoot\voorbereiden.py" $chosen.FullName $template $cache
    if ($LASTEXITCODE -ne 0 -or $id -notmatch '^[a-f0-9]{16}$') { throw 'De lokale kopie is mislukt. Zie de melding hierboven.' }
    $folder = Join-Path $cache "$id\MyProject"
    $project = Join-Path $folder 'MyProject.uproject'
    $passed = Join-Path $cache "$id\getest.txt"
    $binary = Join-Path $folder 'Binaries\Win64\UnrealEditor-MyProject.dll'
    $testVersion = (Get-FileHash -LiteralPath "$PSScriptRoot\proefronde.py").Hash
    if ($forced -or $TestOnly -or !(Test-Path -LiteralPath $binary) -or !(Test-Path -LiteralPath $passed) -or
        [System.IO.File]::ReadAllText($passed) -ne $testVersion) {
        $step = 'C++-build met Visual Studio en Windows SDK'
        [System.IO.File]::WriteAllText($passed, 'opnieuw testen')
        Write-Host '[3/4] Speelkopie bouwen...'
        & $build -EngineRoot $EngineRoot -ProjectDir $folder -SkipRegistration
        if (!$? -or !(Test-Path -LiteralPath $binary)) { throw 'Bouwen mislukt. Controleer de C++-tools van Visual Studio en de Windows SDK.' }
        Write-ResultLine 'C++-build geslaagd.'
        $step = 'Proefronde'
        Write-Host '[4/4] Automatische ronde met lokale testserver. Geen account nodig...'
        & $python -I "$PSScriptRoot\proefronde.py" --editor $editor --project $project --report $report
        if ($LASTEXITCODE -ne 0) { throw 'Geen geslaagde proefronde. De bestaande startlink blijft ongewijzigd.' }
        [System.IO.File]::WriteAllText($passed, $testVersion)
    } else {
        Write-ResultLine 'Dezelfde speelkopie is eerder gebouwd en lokaal getest.'
    }
    if ($TestOnly) { Write-ResultLine 'Alleen getest. De startlink en website zijn ongewijzigd.'; exit 0 }
    $step = 'Startlink'
    & "$bundle\Software\tools\register-protocol.ps1" -GameExe $editor -Project $project -ApiUrl 'https://sppr-api.onrender.com'
    [System.IO.File]::WriteAllText($lastSelection, $chosen.FullName)
    Write-ResultLine 'De startlink is gekoppeld. De online score moet je nog in het spel controleren.'
    $step = 'Website'
    Write-Host 'Log in en kies My Account > Speel. Deze ronde telt mee op de gedeelde API.'
    & $python -I "$PSScriptRoot\website.py" --site "$bundle\Website"
    if ($LASTEXITCODE -ne 0) { throw 'De website kon niet starten. Controleer de melding hierboven.' }
} catch {
    $message = $_.Exception.Message
    [Console]::Error.WriteLine($message)
    # Het deelbare verslag bevat alleen vaste meldingen en relatieve assetnamen.
    $detail = if ($message.StartsWith('Deze onderdelen van Content')) { " - $message" } else { '' }
    Write-ResultLine "Gestopt bij $step$detail"
    exit 1
}
