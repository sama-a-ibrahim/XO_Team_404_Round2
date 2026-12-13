@echo off
setlocal enabledelayedexpansion
taskkill /F /IM game.exe >nul 2>&1
set FILES=
for %%f in (*.cpp) do (
    echo %%f| findstr /I /B /C:"test_" /C:"run_" /C:"GUI_" /C:"main_" /C:"XO-Windows" >nul || set FILES=!FILES! %%f
)
g++ -std=c++17 !FILES! -o game
if %errorlevel%==0 (
    echo Build OK
    game.exe
) else (
    echo Build FAILED
)
pause