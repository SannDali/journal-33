@echo off
setlocal
cd /d "%~dp0"
set "toolchain=llvm-mingw-20240619-ucrt-x86_64"
if not exist compiler.zip curl.exe -fL --retry 2 "https://github.com/mstorsjo/llvm-mingw/releases/download/20240619/%toolchain%.zip" -o build\compiler.part
if errorlevel 1 exit /b 1
if not exist compiler.zip move /y build\compiler.part compiler.zip >nul
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -Command "$ErrorActionPreference='Stop'; $sha=[Security.Cryptography.SHA256]::Create(); $file=[IO.File]::OpenRead((Join-Path $PWD 'compiler.zip')); try { $hash=[BitConverter]::ToString($sha.ComputeHash($file)).Replace('-',''); if ($hash -ne '810703594A7E3EEA03385B5329C7EA3BD65F5E496B44CF1B68C17FF436D265E7') { throw 'Invalid compiler archive' } } finally { $file.Dispose(); $sha.Dispose() }"
if errorlevel 1 exit /b 1
tar.exe -xf compiler.zip
if errorlevel 1 exit /b 1
"%toolchain%\bin\windres.exe" -c 65001 journal.rc -O coff -o build\journal.o
if errorlevel 1 exit /b 1
"%toolchain%\bin\clang++.exe" main.cpp build\journal.o -std=c++17 -Ibuild/native/include -municode -mwindows -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections -s -static WebView2Loader.dll -lole32 -luuid -lwinhttp -lbcrypt -lversion -o Journal.exe
