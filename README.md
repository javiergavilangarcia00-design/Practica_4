# ReservasCICT_v4 (Multiplataforma: Windows, Linux y macOS)

Plataforma de gestión y reserva de equipos de laboratorio del CICT (Universidad de Córdoba).  
**Integrantes:** Ángel Ordóñez Serrano, Javier Gavilán García y Jesús Jiménez Gámez.

## Qué hace
- **Catálogo:** consulta, filtrado, alta de equipos y cambio de estado (`Disponible`, `Mantenimiento`, `Averiado`, `Baja definitiva`).
- **Reservas:** solicitud por franjas horarias con prioridad automática (`UCO` frente a `Externo`), cancelación y registro de uso real.
- **Incidencias:** reporte de averías con bloqueo automático del equipo y cierre con resolución.
- **Usuarios:** registro de solicitudes y aprobación/denegación de cuentas por el administrador.
- **Facturación:** exportación de informes de uso real a CSV e historial de avisos reciente

## Cómo ejecutar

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

## Vídeo tutorial y documentación
- **Equipo:** 403
- **Vídeo tutorial:** [PINCHA AQUI](https://drive.google.com/file/d/11OVSPADWHrlW3QFQUATq59VIPU8-svND/view usp=drive_link)
- **Documentación:** Manual Técnico y Manual de Usuario entregados en Moodle.