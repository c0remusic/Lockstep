# Packs the VST3 the gate built into <Out>\Lockstep-X.Y.Z-win64.zip, with its README and licences, as
# .github/workflows/lockstep-macos.yml does on macOS. Publishes nothing
param([Parameter(Mandatory)][string]$Out)
$ErrorActionPreference = "Stop"

$root = Split-Path (Split-Path $PSScriptRoot)
$plugin = Join-Path $root "source\elektron\edDrumsPlugin"
$vst3 = Join-Path $root "temp\cmake_lockstep\source\elektron\edDrumsPlugin\edDrumsPlugin_artefacts\Release\VST3\Lockstep.vst3"
$version = (Select-String (Join-Path $plugin "CMakeLists.txt") -Pattern '^project\(edDrumsPlugin VERSION (.*)\)$').Matches[0].Groups[1].Value
$built = (Get-Content (Join-Path $vst3 "Contents\Resources\moduleinfo.json") -Raw | Select-String '"Version": "([^"]*)"').Matches[0].Groups[1].Value
if($built -ne $version)
{
	throw "The VST3 built is version $built, the source's is ${version}: run the gate first"
}

$name = "Lockstep-$version-win64"
$stage = Join-Path $Out $name
$zip = "$stage.zip"
if((Test-Path $stage) -or (Test-Path $zip))
{
	throw "$stage or its zip is already there"
}
New-Item -ItemType Directory $stage | Out-Null
Copy-Item $vst3 $stage -Recurse
Copy-Item (Join-Path $PSScriptRoot "README.txt"), (Join-Path $root "NOTICE.md"), (Join-Path $root "LICENSE.md") $stage
Copy-Item (Join-Path $root "source\elektron\md\mdEngine\LICENSE") (Join-Path $stage "LICENSE-AGPL.txt")
Copy-Item (Join-Path $plugin "resources\lockstep\fonts\OFL.txt") (Join-Path $stage "Barlow-OFL.txt")
Compress-Archive $stage $zip
Get-FileHash $zip -Algorithm SHA256 | Select-Object Hash, Path | Format-List
