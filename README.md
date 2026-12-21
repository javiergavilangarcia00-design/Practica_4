# ReservasCICT_v4 (Multiplataforma: Windows, Linux y macOS)

## Inicio rapido con doble clic

* **Windows**: haz doble clic en `Iniciar_Windows.bat`.
* **Linux**: ejecuta `Iniciar_Linux.sh` (si no se abre, dale permisos con `chmod +x Iniciar_Linux.sh` o usa `ReservasCICT.desktop`).
* **macOS**: haz doble clic en `Iniciar_Mac.command` (si el sistema lo bloquea, ejecuta `chmod +x Iniciar_Mac.command`).

La primera vez compilara automaticamente dentro de `build/` y abrira la interfaz grafica en `http://localhost:8080`. Las siguientes veces arrancara al instante.

## Compilacion manual

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

En Windows con MinGW:
```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
ctest --test-dir build --output-on-failure
.\build\src\reservas_app.exe
```
