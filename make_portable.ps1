# Packs the Release x64 build into dist\DittoModern(.zip). Runs without installing and without admin rights.
param([string]$VsPath = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\2019\Professional")
$ErrorActionPreference = 'Stop'
$root = $PSScriptRoot
$out = Join-Path $root 'dist\DittoModern'
if (Test-Path "$out\Ditto.db") { throw "$out contains a clip database, move that folder first" }

New-Item -ItemType Directory -Force $out, "$out\Addins" | Out-Null
Copy-Item "$root\Release64\Ditto.exe", "$root\Release64\*.dll", "$root\LICENSE" $out -Force
Copy-Item "$root\Release64\Addins\*.dll" "$out\Addins" -Force
Copy-Item "$root\Debug\Language", "$root\Debug\Themes", "$root\Debug\Fonts" $out -Recurse -Force
New-Item -ItemType File -Force "$out\portable" | Out-Null

# app local C++/MFC runtime
$redist = Get-ChildItem "$VsPath\VC\Redist\MSVC\*\x64" -Directory | Sort-Object FullName | Select-Object -Last 1
foreach ($dll in 'Microsoft.VC*.CRT\msvcp140.dll', 'Microsoft.VC*.CRT\vcruntime140.dll', 'Microsoft.VC*.CRT\vcruntime140_1.dll', 'Microsoft.VC*.MFC\mfc140u.dll') {
	Copy-Item (Join-Path $redist.FullName $dll) $out -Force
}

Compress-Archive -Path $out -DestinationPath "$out.zip" -Force
Get-Item "$out.zip" | Select-Object FullName, Length
