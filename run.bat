@echo off
if not exist bin\main.exe (
    echo Executable not found. Run build.bat first.
    pause
    exit /b 1
)
bin\main.exe
