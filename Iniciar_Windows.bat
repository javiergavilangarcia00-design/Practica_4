@echo off
title Reservas CICT
cd /d "%~dp0"

if not exist "build\src\reservas_app.exe" (
    echo Primera ejecucion: compilando Reservas CICT...
    cmake -S . -B build -G "MinGW Makefiles"
    if errorlevel 1 (
        echo.
        echo No se pudo configurar con MinGW Makefiles. Intentando generador por defecto...
        cmake -S . -B build
    )
    cmake --build build
    if errorlevel 1 (
        echo.
        echo Error durante la compilacion. Verifica que tienes CMake y un compilador C++ instalados.
        pause
        exit /b 1
    )
)

echo Iniciando Reservas CICT...
start "" "http://localhost:8080"
"build\src\reservas_app.exe"
