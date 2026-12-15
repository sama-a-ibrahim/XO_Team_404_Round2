@echo off
setlocal enabledelayedexpansion
taskkill /F /IM game_gui.exe >nul 2>&1

windres app.rc -O coff -o app.o
if %errorlevel% neq 0 (
    echo Resource build FAILED
    pause
    exit /b 1
)

set FILES=
for %%f in (*.cpp) do (
    echo %%f| findstr /I /B /C:"test_" /C:"run_" /C:"main" /C:"XO-Windows" >nul || set FILES=!FILES! %%f
)

g++ -std=c++17 !FILES! app.o -o game_gui -mwindows -lgdiplus -lgdi32 -lcomctl32 -lole32 -luuid -lwinmm -ldwmapi
if %errorlevel%==0 (
    echo Build OK
    start game_gui.exe
) else (
    echo Build FAILED
)
pause