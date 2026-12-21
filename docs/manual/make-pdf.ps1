# Prints the manual to docs/Lockstep-manual.pdf with Edge, a sheet a page
$root = Split-Path $PSScriptRoot
$pdf = Join-Path $root "Lockstep-manual.pdf"
$page = ([uri](Join-Path $PSScriptRoot "index.html")).AbsoluteUri
$user = Join-Path $env:TEMP "lockstep-manual-edge"
$edge = "${env:ProgramFiles(x86)}\Microsoft\Edge\Application\msedge.exe"
Start-Process $edge -Wait -ArgumentList "--headless", "--disable-gpu", "--user-data-dir=`"$user`"",
	"--no-pdf-header-footer", "--print-to-pdf=`"$pdf`"", "`"$page`""
Get-Item $pdf | Select-Object Name, Length, LastWriteTime
