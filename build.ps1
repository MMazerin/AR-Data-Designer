param([int]$Minor=9)
$engine="E:/Epic Games/UE_5.$Minor/Engine"
$out=Join-Path $env:TEMP ("MMAR-5.$Minor-"+[guid]::NewGuid())
Write-Output $out
$previous=$env:CL
try {
if ($Minor -le 4) { $env:CL = "$previous /FI`"$PSScriptRoot\Compat.h`"" }
& "$engine/Build/BatchFiles/RunUAT.bat" BuildPlugin "-Plugin=$PSScriptRoot/MMARData.uplugin" "-Package=$out" -TargetPlatforms=Win64 -NoTargetPlatforms -NoP4
} finally { $env:CL=$previous }
exit $LASTEXITCODE

