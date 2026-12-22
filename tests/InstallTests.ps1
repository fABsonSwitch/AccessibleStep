param([Parameter(Mandatory=$true)][string]$Zip)
$ErrorActionPreference='Stop'
$dir=Join-Path (Get-Location) ('build/verify-'+[guid]::NewGuid().ToString('N'))
$instance="$dir/fixture"
$dest="$instance/mods/fABs Accessible Step"
Expand-Archive -LiteralPath $Zip -DestinationPath "$dir/package"
New-Item -ItemType Directory "$instance/.levilauncher","$instance/mods/LeviLamina","$instance/mods/ModMenuBE" | Out-Null
'{"gameVersion":"1.26.60.05"}' | Set-Content "$instance/.levilauncher/instance.json"
'{"version":"26.60.14"}' | Set-Content "$instance/mods/LeviLamina/manifest.json"
'{"version":"0.3.0"}' | Set-Content "$instance/mods/ModMenuBE/manifest.json"
New-Item -ItemType File "$instance/mods/LeviLamina/LeviLamina.dll","$instance/mods/ModMenuBE/ModMenuBE.dll" | Out-Null
$install="$dir/package/Install.ps1"
& $install -Instance $instance
if(!(Test-Path "$dest/FABsAccessibleStep.dll")){throw 'Missing DLL'}
New-Item -ItemType Directory "$dest/config" | Out-Null
'keep' | Set-Content "$dest/config/stride.cfg"
& $install -Instance $instance
if((Get-Content "$dest/config/stride.cfg") -ne 'keep'){throw 'Lost preferences'}
& $install -Instance $instance -Rollback
if((Get-Content "$dest/config/stride.cfg") -ne 'keep'){throw 'Rollback failed'}
& $install -Instance $instance -Rollback
if(Test-Path $dest){throw 'Removal failed'}
'{"gameVersion":"1.26.71.01"}' | Set-Content "$instance/.levilauncher/instance.json"
try{& $install -Instance $instance; throw 'Accepted incompatible game'} catch {if($_.Exception.Message -notmatch 'Incompatible instance'){throw}}
'PASS install, upgrade, preferences, rollback, removal and version rejection'
