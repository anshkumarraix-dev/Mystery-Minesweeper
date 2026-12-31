@echo off
cd /d "%~dp0"
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 || goto fail
cmake --build build --config Release --parallel 2 || goto fail
ctest --test-dir build -C Release --output-on-failure || goto fail
cd build\Release
mystery.exe
if errorlevel 1 goto fail
exit /b
:fail
echo See README.md for prerequisites and troubleshooting.
pause
