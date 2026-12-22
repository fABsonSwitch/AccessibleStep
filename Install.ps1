param([string]$Instance,[switch]$Rollback)
$ErrorActionPreference="Stop"
$name="fABs Accessible Step"
function Read-Manifest([string]$Folder) {
    Get-Content -Raw -LiteralPath (Join-Path $Folder 'manifest.json') | ConvertFrom-Json
}
function Test-Instance([string]$Folder) {
    try {
        $game = Get-Content -LiteralPath "$Folder/.levilauncher/instance.json" -Raw | ConvertFrom-Json
        $ll = Read-Manifest "$Folder/mods/LeviLamina"
        $menu = Read-Manifest "$Folder/mods/ModMenuBE"
        return ($game.gameVersion -eq '1.26.60.05' -and $ll.version -eq '26.60.14' -and
            $menu.version -eq '0.3.0' -and (Test-Path -LiteralPath "$Folder/mods/LeviLamina/LeviLamina.dll") -and
            (Test-Path -LiteralPath "$Folder/mods/ModMenuBE/ModMenuBE.dll"))
    } catch {return $false}
}
if (!$Instance) {
    $root=Join-Path $env:LOCALAPPDATA 'LeviLauncher'
    $cfg=Join-Path $env:APPDATA 'LeviLauncher/config.json'
    if(Test-Path -LiteralPath $cfg){
        $custom=(Get-Content -Raw -LiteralPath $cfg | ConvertFrom-Json).base_root
        if($custom){$root=$custom}
    }
    $items=@(Get-ChildItem -Directory -LiteralPath "$root/Instances" | Where-Object {Test-Instance $_.FullName})
    if(!$items.Count){throw 'Requires Bedrock 1.26.60.05, LeviLamina 26.60.14 and ModMenuBE 0.3.0.'}
    for($i=0;$i -lt $items.Count;$i++){Write-Host "[$($i+1)] $($items[$i].Name)"}
    $choice=[int](Read-Host 'Choose a LeviLauncher instance')
    if($choice -lt 1 -or $choice -gt $items.Count){throw 'No instance selected.'}
    $Instance=$items[$choice-1].FullName
}
$Instance=(Resolve-Path -LiteralPath $Instance).Path
if(!(Test-Instance $Instance)){throw 'Incompatible instance. Check game, loader and ModMenuBE versions.'}
if(Get-Process -Name 'Minecraft.Windows' -ErrorAction SilentlyContinue | Where-Object {!$_.Path -or $_.Path -eq "$Instance\Minecraft.Windows.exe"}){
    throw 'Close the game first.'
}
$dest=Join-Path $Instance "mods\$name"
$archive=Join-Path $Instance 'Step Backups'
$stamp=[guid]::NewGuid().ToString('N')
$stage=Join-Path $archive "$stamp.new"
$backup=Join-Path $archive "$stamp.previous"
$existing=Test-Path -LiteralPath $dest
if($existing){
    if((Get-Item -LiteralPath $dest).Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'Linked mod directory. Install manually.'}
    $old=Read-Manifest $dest
    if($old.name -ne $name -or $old.entry -ne 'FABsAccessibleStep.dll'){throw 'Unexpected mod folder. No changes made.'}
}
if($Rollback){
    if(!$existing){throw 'No installation found.'}
    $last=Get-ChildItem -LiteralPath $archive -Filter '*.previous' -Directory -ErrorAction SilentlyContinue |
        Sort-Object LastWriteTime -Descending | Select-Object -First 1
    if($last){$stage=$last.FullName}else{$stage=$null}
    $backup=Join-Path $archive "$stamp.removed"
} else {
    $source=Join-Path $PSScriptRoot "mods\$name"
    $m=Read-Manifest $source
    if($m.name -ne $name -or $m.entry -ne 'FABsAccessibleStep.dll' -or $m.platform -ne 'client'){throw 'Unexpected package.'}
    foreach($line in Get-Content -LiteralPath "$PSScriptRoot/Checksums.txt"){
        $hash,$path=$line -split '  ',2
        if((Get-FileHash -LiteralPath (Join-Path $PSScriptRoot $path)).Hash -ne $hash){throw "Checksum mismatch in $path"}
    }
    New-Item -ItemType Directory -Path $stage | Out-Null
    Copy-Item -Path "$source/*" -Destination $stage -Recurse
    if($existing -and (Test-Path -LiteralPath "$dest/config")){
        Copy-Item -LiteralPath "$dest/config" -Destination $stage -Recurse
    }
}
New-Item -ItemType Directory -Force -Path $archive | Out-Null
if($existing){Move-Item -LiteralPath $dest -Destination $backup; (Get-Item $backup).LastWriteTime=Get-Date}
try {
    if($stage){Move-Item -LiteralPath $stage -Destination $dest}
} catch {
    if($existing -and !(Test-Path -LiteralPath $dest)){Move-Item -LiteralPath $backup -Destination $dest}
    throw
}
if($Rollback){Write-Host 'Previous state restored.'}
else {Write-Host "Installed $name. Open ModMenuBE with F8 to adjust your step."}
