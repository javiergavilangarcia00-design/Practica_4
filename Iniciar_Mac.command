#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"

if [ ! -f "build/src/reservas_app" ]; then
    echo "Primera ejecucion: compilando Reservas CICT..."
    cmake -S . -B build
    cmake --build build
fi

echo "Iniciando Reservas CICT..."
./build/src/reservas_app
