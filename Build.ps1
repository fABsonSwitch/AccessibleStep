param([switch]$Probe)
$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    $trace = if ($Probe) {'y'} else {'n'}
    xmake f -m release -a x64 --target_type=client "--step_probe=$trace" -y
    if($LASTEXITCODE){throw 'xmake configuration failed'}
    xmake -y
    if($LASTEXITCODE){throw 'Compilation failed'}
    if($Probe){return}
    $name='fABs Accessible Step'
    $stage="build/package-$([guid]::NewGuid().ToString('N'))"
    $dest="$stage/mods/$name"
    New-Item -ItemType Directory $dest | Out-Null
    Copy-Item "bin/$name/FABsAccessibleStep.dll","bin/$name/manifest.json",icon.png,LICENSE,ModMenuBE-MIT.txt,Template-CC0.txt -Destination $dest
    Copy-Item Install.ps1,Install.cmd,Rollback.cmd,README.md,TESTS.md,CHANGELOG.md,icon.png -Destination $stage
    Get-ChildItem -LiteralPath $dest -File | ForEach-Object {
        "$((Get-FileHash -LiteralPath $_.FullName).Hash)  mods\$name\$($_.Name)"
    } | Set-Content "$stage/Checksums.txt" -Encoding ascii
    $zip="AccessibleStep-client-windows-x64.zip"
    Compress-Archive -Path "$stage/*" -DestinationPath $zip -Force
    Get-FileHash $zip | Format-List
} finally {Pop-Location}
