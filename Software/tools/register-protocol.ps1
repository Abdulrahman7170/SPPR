# Registreert coincollector:// zodat de website de Unreal-game kan openen.
# Eenmalig uitvoeren op de pc waar de game staat (geen admin nodig, alleen voor jouw Windows-account).
#
#   powershell -ExecutionPolicy Bypass -File tools\register-protocol.ps1 -GameExe "C:\Games\CoinCollector\CoinCollector.exe"
#
# Daarna start een link als  coincollector://start?token=ABC  de game met die link als argument.
# Verwijderen: Remove-Item -Recurse HKCU:\Software\Classes\coincollector

param(
    [Parameter(Mandatory = $true)][string]$GameExe,
    [string]$Protocol = "coincollector"
)

if (-not (Test-Path $GameExe)) { throw "Game niet gevonden: $GameExe" }
$GameExe = (Resolve-Path $GameExe).Path
$root = "HKCU:\Software\Classes\$Protocol"

New-Item -Path $root -Force | Out-Null
Set-ItemProperty -Path $root -Name "(default)" -Value "URL:Coin Collector"
Set-ItemProperty -Path $root -Name "URL Protocol" -Value ""
New-Item -Path "$root\DefaultIcon" -Force | Out-Null
Set-ItemProperty -Path "$root\DefaultIcon" -Name "(default)" -Value "`"$GameExe`",0"
New-Item -Path "$root\shell\open\command" -Force | Out-Null
Set-ItemProperty -Path "$root\shell\open\command" -Name "(default)" -Value "`"$GameExe`" `"%1`""

Write-Host "Klaar: ${Protocol}:// opent nu $GameExe"
