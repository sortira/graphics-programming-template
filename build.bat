@echo off
REM Build script for the OpenGL template using MinGW-w64 (gcc)
SETLOCAL ENABLEDELAYEDEXPANSION

if not exist bin mkdir bin

REM Compile both sources. Edit this line if you use a different toolchain.
gcc -std=c11 -O2 -Wall -o bin\main.exe src\main.c src\program.c -lgdi32 -lopengl32 -luser32
if %ERRORLEVEL% NEQ 0 (
    echo Build failed.
    pause
    exit /b %ERRORLEVEL%
)

echo Build succeeded. Executable: bin\main.exe
pause

ENDLOCAL
