@echo off
set ROOT=%~dp0
if not exist "%ROOT%ihanoipctl.exe" (
  where gcc >nul 2>nul
  if errorlevel 1 (echo Install MinGW-w64 GCC first.& exit /b 1)
  gcc -std=c11 -O2 -Wall -Wextra -I "%ROOT%include" "%ROOT%src\main.c" -o "%ROOT%ihanoipctl.exe"
  if errorlevel 1 exit /b %errorlevel%
)
"%ROOT%ihanoipctl.exe" %*
exit /b %errorlevel%
