# Registreert coincollector:// zodat de website de Unreal-game kan openen.
# Eenmalig uitvoeren op de pc waar de game staat (geen admin nodig, alleen voor jouw Windows-account).
#
#   powershell -ExecutionPolicy Bypass -File tools\register-protocol.ps1 -GameExe "C:\Games\CoinCollector\CoinCollector.exe"
#
# Voor Unreal Editor: geef ook -Project "C:\pad\MyProject.uproject" mee.
# Lokaal testen: voeg -ApiUrl "http://127.0.0.1:8000" toe.
# Verwijderen: Remove-Item -Recurse HKCU:\Software\Classes\coincollector

param(
    [Parameter(Mandatory = $true)][string]$GameExe,
    [ValidatePattern('\A[a-zA-Z][a-zA-Z0-9+.-]*\z')][string]$Protocol = "coincollector",
    [string]$Project = "",
    [string]$ApiUrl = ""
)

$ErrorActionPreference = 'Stop'
$Protocol = $Protocol.ToLowerInvariant()
if ($GameExe -notlike '*.exe' -or -not (Test-Path -LiteralPath $GameExe -PathType Leaf)) {
    throw "Game niet gevonden: $GameExe"
}
$GameExe = (Resolve-Path -LiteralPath $GameExe).ProviderPath
if ($Project) {
    if ($Project -notlike '*.uproject' -or -not (Test-Path -LiteralPath $Project -PathType Leaf)) {
        throw "Unreal-project niet gevonden: $Project"
    }
    $Project = (Resolve-Path -LiteralPath $Project).ProviderPath
}
if ($ApiUrl) {
    $uri = [Uri]$ApiUrl
    if (-not $uri.IsAbsoluteUri -or $uri.Scheme -notin 'http','https' -or -not $uri.Host -or
        $uri.UserInfo -or $uri.Query -or $uri.Fragment) {
        throw 'Gebruik een http(s)-adres zonder inloggegevens, query of fragment.'
    }
    $ApiUrl = $uri.AbsoluteUri.TrimEnd('/')
}

$folder = Join-Path $env:LOCALAPPDATA 'SPPR\Launcher'
[System.IO.Directory]::CreateDirectory($folder) | Out-Null
$launcher = Join-Path $folder "${Protocol}Launcher.exe"
$compiler = Join-Path $env:WINDIR 'Microsoft.NET\Framework\v4.0.30319\csc.exe'
& $compiler /nologo /target:winexe /optimize+ "/out:$launcher" "$PSScriptRoot\CoinCollectorLauncher.cs"
if ($LASTEXITCODE -ne 0) { throw 'De launcher kon niet worden gebouwd.' }
[System.IO.File]::WriteAllLines("$launcher.txt", [string[]]@($Protocol, $GameExe, $Project, $ApiUrl))

$root = "HKCU:\Software\Classes\$Protocol"
foreach ($key in @($root, "$root\DefaultIcon", "$root\shell\open\command")) {
    if (-not (Test-Path -LiteralPath $key)) { New-Item -Path $key -Force | Out-Null }
}
Set-ItemProperty -Path $root -Name "(default)" -Value "URL:Coin Collector"
Set-ItemProperty -Path $root -Name "URL Protocol" -Value ""
Set-ItemProperty -Path "$root\DefaultIcon" -Name "(default)" -Value "`"$GameExe`",0"
Set-ItemProperty -Path "$root\shell\open\command" -Name "(default)" -Value "`"$launcher`" `"%1`""

Write-Host "Klaar: ${Protocol}:// opent nu $GameExe"
