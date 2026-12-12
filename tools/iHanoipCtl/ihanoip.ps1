$ErrorActionPreference = "Stop"
$root = Split-Path -Parent $MyInvocation.MyCommand.Path
$exe = Join-Path $root "ihanoipctl.exe"

# Profile listing is intentionally available without a C compiler.
if ($args.Count -gt 0 -and $args[0] -eq "profiles") {
  Write-Host "Experimental target profiles (not compatibility claims):"
  Write-Host " 1) iOS 16.5 | Darwin 22.x (exact build mapping to verify)"
  Write-Host " 2) iOS 17.2 | Darwin 23.x (exact build mapping to verify)"
  Write-Host " 3) iOS 18.2 | Darwin 24.x (exact build mapping to verify)"
  Write-Host " 4) iOS 26.2 | Darwin mapping not yet verified"
  Write-Host " 5) iOS 27.2 | Darwin mapping not yet verified"
  exit 0
}

if (!(Test-Path $exe)) {
  $gcc = Get-Command gcc -ErrorAction SilentlyContinue
  if (!$gcc) {
    Write-Error "A C compiler is required for '$($args[0])'. Install MinGW-w64 GCC (or GCC via MSYS2), add its bin folder to PATH, then reopen PowerShell. The 'profiles' command does not require GCC."
    exit 1
  }
  & $gcc.Source -std=c11 -O2 -Wall -Wextra -I (Join-Path $root "include") (Join-Path $root "src\main.c") -o $exe
  if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}
& $exe @args
exit $LASTEXITCODE
