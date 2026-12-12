$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$exe = Join-Path $root "ihanoipctl.exe"
if (!(Test-Path $exe)) {
  if (!(Get-Command gcc -ErrorAction SilentlyContinue)) { Write-Error "Install MinGW-w64 GCC first."; exit 1 }
  gcc -std=c11 -O2 -Wall -Wextra -I (Join-Path $root "include") (Join-Path $root "src\main.c") -o $exe
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}
& $exe @args
exit $LASTEXITCODE
