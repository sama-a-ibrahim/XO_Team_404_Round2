@echo off
taskkill /F /IM gui.exe >nul 2>&1
windres app.rc -O coff -o app.o
if %errorlevel% neq 0 (
    echo Resource build FAILED
    exit /b 1
)
g++ -std=c++17 GUI_Main.cpp Misere_ttt.cpp Misere_ttt_AI.cpp FourXFour_ttt.cpp FourXFour_ttt_AI.cpp app.o -o gui.exe -mwindows -lgdiplus -lgdi32 -lole32
if %errorlevel%==0 (
    echo Build OK
    start "" gui.exe
) else (
    echo Build FAILED
)