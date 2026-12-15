# Een aparte arena met dezelfde C++-module, voor pc's zonder de originele 5.8-assets.
param([string]$EngineRoot, [switch]$Register, [string]$ApiUrl = 'https://sppr-api.onrender.com')
$ErrorActionPreference = 'Stop'
if (!$EngineRoot) {
    $installed = Get-ChildItem 'HKLM:\SOFTWARE\EpicGames\Unreal Engine' |
        Where-Object { $_.PSChildName -match '^5\.[5-8]$' } |
        Sort-Object PSChildName -Descending | Select-Object -First 1
    if (!$installed) { throw 'Geef de Unreal-map op met -EngineRoot.' }
    $EngineRoot = $installed.GetValue('InstalledDirectory')
}
$engine = Join-Path $EngineRoot 'Engine'
$version = Get-Content "$engine\Build\Build.version" -Raw | ConvertFrom-Json
$ue = "$($version.MajorVersion).$($version.MinorVersion)"
$target = Join-Path $env:LOCALAPPDATA "SPPR\Arena-$ue\MyProject"
$project = "$target\MyProject.uproject"
New-Item -ItemType Directory -Force -Path "$target\Content", "$target\Config", "$target\Source" | Out-Null
$source = Join-Path $PSScriptRoot 'MyProject'
# Alleen de broncode, zodat oudere editors geen 5.8-levels of oude builds laden.
& robocopy.exe "$source\Source" "$target\Source" /E /NFL /NDL /NJH /NJS /NP | Out-Null
if ($LASTEXITCODE -ge 8) { throw 'Kopiëren van de module is mislukt.' }
$descriptor = Get-Content "$source\MyProject.uproject" -Raw | ConvertFrom-Json
$descriptor.EngineAssociation = $ue
$descriptor | ConvertTo-Json -Depth 10 | Set-Content -LiteralPath $project -Encoding ASCII
@'
[/Script/EngineSettings.GameMapsSettings]
GameDefaultMap=/Engine/Maps/Entry
EditorStartupMap=/Engine/Maps/Entry
GlobalDefaultGameMode=/Script/MyProject.SpprArenaMode

[/Script/WindowsTargetPlatform.WindowsTargetSettings]
DefaultGraphicsRHI=DefaultGraphicsRHI_DX11

[/Script/Engine.RendererSettings]
r.DefaultFeature.MotionBlur=False
r.DefaultFeature.AutoExposure=False
'@ | Set-Content "$target\Config\DefaultEngine.ini" -Encoding ASCII
& "$engine\Build\BatchFiles\Build.bat" MyProjectEditor Win64 Development "-Project=$project" -WaitMutex -NoHotReloadFromIDE -MaxParallelActions=5
if ($LASTEXITCODE -ne 0) { throw 'Unreal-build mislukt. Bekijk de fout hierboven.' }
$editor = "$engine\Binaries\Win64\UnrealEditor.exe"
if ($Register) {
    & "$PSScriptRoot\..\Software\tools\register-protocol.ps1" -GameExe $editor -Project $project -ApiUrl $ApiUrl
}
Write-Host "Gereed: $project"
