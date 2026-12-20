# Python fourni par Unreal / Unreal bundled Python
$ErrorActionPreference = 'Stop'
$roots = @()
if ($env:MMAR_ENGINE) { $roots += $env:MMAR_ENGINE }
foreach ($install in 'E:/Epic Games','C:/Program Files/Epic Games') {
    foreach ($minor in 9..0) { $roots += "$install/UE_5.$minor/Engine" }
}
foreach ($root in $roots) {
    $base = Join-Path $root 'Binaries/ThirdParty/Python3'
    foreach ($relative in 'Win64/python.exe','3.13/Win64/python.exe','3.11/Win64/python.exe') {
        $python = Join-Path $base $relative
        if (Test-Path -LiteralPath $python -PathType Leaf) {
            & $python -X utf8 "$PSScriptRoot/feed.py" @args
            exit $LASTEXITCODE
        }
    }
}
throw 'Définissez MMAR_ENGINE vers le dossier Engine / Set MMAR_ENGINE to the Engine directory'
