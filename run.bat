@echo off
echo Compiling Hashira Placements Assignment...
g++ -o code code.cpp
if errorlevel 1 (
    echo Compilation failed!
    pause
    exit /b 1
)

echo.
echo Running the program...
echo.
code.exe

echo.
echo Program completed.
pause
