@echo off
setlocal
cd /d "%~dp0"
set "iscc=ISCC.exe"
if exist "%LOCALAPPDATA%\Programs\Inno Setup 6\ISCC.exe" set "iscc=%LOCALAPPDATA%\Programs\Inno Setup 6\ISCC.exe"
if exist "%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe" set "iscc=%ProgramFiles(x86)%\Inno Setup 6\ISCC.exe"
if exist "tools\inno\ISCC.exe" set "iscc=tools\inno\ISCC.exe"
"%iscc%" journal.iss
if errorlevel 1 exit /b 1
cd ..
if exist "%ProgramFiles%\Windows Defender\MpCmdRun.exe" "%ProgramFiles%\Windows Defender\MpCmdRun.exe" -Scan -ScanType 3 -File "%CD%\setup.exe"
if errorlevel 1 exit /b 1
powershell.exe -NoProfile -Command "$ErrorActionPreference='Stop'; $hash=[Security.Cryptography.SHA256]::Create(); $sum=[BitConverter]::ToString($hash.ComputeHash([IO.File]::ReadAllBytes((Join-Path $PWD 'setup.exe')))).Replace('-','').ToLowerInvariant(); [IO.File]::WriteAllText((Join-Path $PWD 'SHA256SUMS.txt'),$sum+'  setup.exe'+[Environment]::NewLine,[Text.Encoding]::ASCII)"
exit /b %errorlevel%
