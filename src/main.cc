#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Administrador.h"
#include "EstadoCuenta.h"
#include "EstadoEquipo.h"
#include "EstadoReserva.h"
#include "GestorIncidencias.h"
#include "GestorReservas.h"
#include "GestorUsuarios.h"
#include "Incidencia.h"
#include "Investigador.h"
#include "Reserva.h"
#include "Usuario.h"

namespace {

const std::string FECHA_ACTUAL = "2026-12-20";
constexpr int HORA_ACTUAL = 19;

bool leerLinea(const std::string& mensaje, std::string& salida) {
    std::cout << mensaje;
    return static_cast<bool>(std::getline(std::cin, salida));
}

bool leerEntero(const std::string& mensaje, int& valor) {
    while (true) {
        std::string entrada;
        if (!leerLinea(mensaje, entrada)) {
            return false;
        }
        try {
            std::size_t pos = 0;
            int numero = std::stoi(entrada, &pos);
            if (pos == entrada.size()) {
                valor = numero;
                return true;
            }
        } catch (const std::exception&) {
        }
        std::cout << "Introduce un numero entero valido.\n";
    }
}

void cargarDatosPrueba(GestorUsuarios& gestorUsuarios,
                       GestorReservas& gestorReservas,
                       GestorIncidencias& gestorIncidencias) {
    gestorUsuarios.agregarUsuario(std::make_unique<Administrador>(
        1, "Angel Ordonez", "12345678A", "admin@uco.es", "CICT UCO", "admin123"));

    gestorUsuarios.agregarUsuario(std::make_unique<Investigador>(
        2, "Laura Gomez", "23456789B", "laura.gomez@uco.es",
        "Dpto. Informatica", "1234", TipoInvestigador::UCO, "",
        EstadoCuenta::Pendiente));

    gestorUsuarios.agregarUsuario(std::make_unique<Investigador>(
        3, "Carlos Ruiz", "34567890C", "carlos.ruiz@biotech.es",
        "BioTech Sur", "1234", TipoInvestigador::Externo, "BioTech Sur",
        EstadoCuenta::Pendiente));

    gestorUsuarios.agregarUsuario(std::make_unique<Investigador>(
        4, "Marta Lopez", "45678901D", "marta.lopez@uco.es",
        "Dpto. Quimica", "1234", TipoInvestigador::UCO, "",
        EstadoCuenta::Pendiente));

    gestorUsuarios.agregarUsuario(std::make_unique<Investigador>(
        5, "Ana Torres", "56789012E", "ana.torres@uco.es",
        "Dpto. Biologia", "1234", TipoInvestigador::UCO, "",
        EstadoCuenta::Aprobado));

    gestorUsuarios.agregarUsuario(std::make_unique<Investigador>(
        6, "Diego Perez", "67890123F", "diego.perez@empresa.es",
        "BioLab SL", "1234", TipoInvestigador::Externo, "BioLab SL",
        EstadoCuenta::Aprobado));

    // Equipos de prueba para HU-06
    gestorIncidencias.registrarEquipo(1, "Microscopio Electronico", EstadoEquipo::Disponible);
    gestorIncidencias.registrarEquipo(2, "Espectrometro de Masas", EstadoEquipo::Disponible);
    gestorIncidencias.registrarEquipo(3, "Cromatografo Liquido", EstadoEquipo::Disponible);

    // 101: a 63h de distancia -> modificable y cancelable
    gestorReservas.agregarReserva(Reserva(101, 5, 1, "2026-12-23", 10, 12, false));
    // 102: a 15h de distancia (< 24h) -> bloqueada por la politica de antelacion
    gestorReservas.agregarReserva(Reserva(102, 5, 2, "2026-12-21", 10, 12, true));
    // 103: de Diego (ID 6), contigua a la 101 -> sirve para probar solapamientos y averias
    gestorReservas.agregarReserva(Reserva(103, 6, 1, "2026-12-23", 12, 14, false));
}

void mostrarUsuario(const Usuario& usuario, const GestorUsuarios& gestor) {
    std::cout << "  [ID " << usuario.getIdUsuario() << "] "
              << usuario.getNombre()
              << " | DNI: " << usuario.getDniPasaporte()
              << " | Correo: " << usuario.getCorreoInstitucional()
              << " | Afiliacion: " << usuario.getAfiliacion()
              << " | Rol: " << usuario.getRol();

    if (const auto* inv = dynamic_cast<const Investigador*>(&usuario)) {
        if (!inv->getEmpresa().empty()) {
            std::cout << " | Empresa: " << inv->getEmpresa();
        }
    }

    std::cout << " | Estado: " << estadoCuentaToString(usuario.getEstado());

    if (usuario.getEstado() == EstadoCuenta::Rechazado) {
        std::string motivo = gestor.getMotivoRechazo(usuario.getIdUsuario());
        if (!motivo.empty()) {
            std::cout << " | Motivo: " << motivo;
        }
    }
    std::cout << '\n';
}

void mostrarListaUsuarios(const std::vector<Usuario*>& lista,
                          const GestorUsuarios& gestor,
                          const std::string& mensajeVacio) {
    if (lista.empty()) {
        std::cout << mensajeVacio << '\n';
        return;
    }
    for (const Usuario* usuario : lista) {
        mostrarUsuario(*usuario, gestor);
    }
}

void mostrarReservas(const std::vector<Reserva>& reservas,
                     const std::string& mensajeVacio) {
    if (reservas.empty()) {
        std::cout << mensajeVacio << '\n';
        return;
    }
    for (const auto& r : reservas) {
        std::cout << "  [Reserva " << r.getIdReserva() << "]"
                  << " | Equipo: " << r.getIdEquipo()
                  << " | Fecha: " << r.getFecha()
                  << " | Franja: " << r.getHoraInicio() << ":00-" << r.getHoraFin() << ":00"
                  << " | Estado: " << estadoReservaToString(r.getEstado()) << '\n';
    }
}

void mostrarEquipos(const GestorIncidencias& gestorIncidencias) {
    const auto equipos = gestorIncidencias.listarEquipos();
    if (equipos.empty()) {
        std::cout << "  No hay equipos registrados.\n";
        return;
    }
    for (const auto& eq : equipos) {
        std::cout << "  [Equipo " << eq.idEquipo << "] "
                  << eq.nombre
                  << " | Estado: " << estadoEquipoToString(eq.estado)
                  << " | Reservable: " << (eq.estado == EstadoEquipo::Disponible ? "Si" : "No")
                  << '\n';
    }
}

void mostrarIncidencias(const std::vector<Incidencia>& incidencias) {
    if (incidencias.empty()) {
        std::cout << "  No hay partes de incidencia registrados.\n";
        return;
    }
    for (const auto& inc : incidencias) {
        std::cout << "  [Parte " << inc.getIdIncidencia() << "]"
                  << " | Equipo: " << inc.getIdEquipo()
                  << " | Usuario ID: " << inc.getIdUsuario()
                  << " | Fecha: " << inc.getFechaReporte()
                  << " | Estado: " << (inc.estaAbierta() ? "Abierta" : "Cerrada")
                  << " | Fallo: " << inc.getDescripcion() << '\n';
    }
}

void panelAdministrador(const Administrador& admin, GestorUsuarios& gestor) {
    while (true) {
        std::cout << "\n--- Panel de Administrador (" << admin.getNombre() << ") ---\n"
                  << "1. Listar solicitudes pendientes\n"
                  << "2. Aprobar usuario pendiente\n"
                  << "3. Rechazar usuario pendiente\n"
                  << "4. Ver todos los usuarios\n"
                  << "0. Cerrar sesion\n";

        int opcion = -1;
        if (!leerEntero("Opcion: ", opcion) || opcion == 0) {
            return;
        }

        switch (opcion) {
            case 1:
                std::cout << "\nSolicitudes pendientes:\n";
                mostrarListaUsuarios(admin.listarPendientes(gestor), gestor,
                                     "  No hay solicitudes pendientes.");
                break;

            case 2: {
                auto pendientes = admin.listarPendientes(gestor);
                std::cout << "\nSolicitudes pendientes:\n";
                mostrarListaUsuarios(pendientes, gestor,
                                     "  No hay solicitudes pendientes.");
                if (pendientes.empty()) {
                    break;
                }

                int id = -1;
                if (!leerEntero("ID del usuario a aprobar: ", id)) {
                    return;
                }

                std::cout << "Rol a asignar (1. Investigador UCO | 2. Investigador Externo): ";
                int opcionRol = -1;
                if (!leerEntero("", opcionRol)) {
                    return;
                }

                if (opcionRol != 1 && opcionRol != 2) {
                    std::cout << "Rol no valido. Operacion cancelada.\n";
                    break;
                }

                TipoInvestigador tipo = (opcionRol == 1)
                                            ? TipoInvestigador::UCO
                                            : TipoInvestigador::Externo;

                if (admin.aprobarUsuario(gestor, id, tipo)) {
                    std::cout << "Usuario " << id << " aprobado como "
                              << tipoInvestigadorToString(tipo) << ".\n";
                } else {
                    std::cout << "No se pudo aprobar (ID inexistente, no es investigador o ya no esta pendiente).\n";
                }
                break;
            }

            case 3: {
                auto pendientes = admin.listarPendientes(gestor);
                std::cout << "\nSolicitudes pendientes:\n";
                mostrarListaUsuarios(pendientes, gestor,
                                     "  No hay solicitudes pendientes.");
                if (pendientes.empty()) {
                    break;
                }

                int id = -1;
                if (!leerEntero("ID del usuario a rechazar: ", id)) {
                    return;
                }

                std::string motivo;
                if (!leerLinea("Motivo del rechazo (opcional): ", motivo)) {
                    return;
                }

                if (admin.rechazarUsuario(gestor, id, motivo)) {
                    std::cout << "Usuario " << id << " rechazado.\n";
                } else {
                    std::cout << "No se pudo rechazar (ID inexistente o ya no esta pendiente).\n";
                }
                break;
            }

            case 4:
                std::cout << "\nTodos los usuarios registrados:\n";
                mostrarListaUsuarios(gestor.listarTodos(), gestor,
                                     "  No hay usuarios registrados.");
                break;

            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
    }
}

void panelInvestigador(const Investigador& investigador,
                       GestorReservas& gestorReservas,
                       GestorIncidencias& gestorIncidencias) {
    while (true) {
        std::cout << "\n--- Panel de Investigador (" << investigador.getNombre() << ") ---\n"
                  << "Rol: " << investigador.getRol()
                  << " | Prioridad: " << investigador.obtenerPrioridad()
                  << " | Fecha sistema: " << FECHA_ACTUAL << " " << HORA_ACTUAL << ":00\n"
                  << "1. Ver mis reservas\n"
                  << "2. Modificar reserva activa (HU-04)\n"
                  << "3. Cancelar reserva activa (HU-04)\n"
                  << "4. Comprobar disponibilidad de franja\n"
                  << "5. Abrir parte de incidencia (HU-06)\n"
                  << "6. Ver equipos y estado actual\n"
                  << "7. Ver partes de incidencia\n"
                  << "0. Cerrar sesion\n";

        int opcion = -1;
        if (!leerEntero("Opcion: ", opcion) || opcion == 0) {
            return;
        }

        switch (opcion) {
            case 1:
                std::cout << "\nTus reservas:\n";
                mostrarReservas(gestorReservas.listarPorUsuario(investigador.getIdUsuario()),
                                "  No tienes reservas registradas.");
                break;

            case 2: {
                auto mias = gestorReservas.listarPorUsuario(investigador.getIdUsuario());
                mostrarReservas(mias, "  No tienes reservas registradas.");
                if (mias.empty()) {
                    break;
                }

                int idReserva = -1;
                std::string nuevaFecha;
                int nuevaInicio = 0;
                int nuevaFin = 0;
                if (!leerEntero("ID de la reserva a modificar: ", idReserva) ||
                    !leerLinea("Nueva fecha (AAAA-MM-DD): ", nuevaFecha) ||
                    !leerEntero("Nueva hora de inicio (0-23): ", nuevaInicio) ||
                    !leerEntero("Nueva hora de fin (1-24): ", nuevaFin)) {
                    return;
                }

                const Reserva* r = gestorReservas.buscarPorId(idReserva);
                if (r != nullptr && !gestorIncidencias.equipoReservable(r->getIdEquipo())) {
                    EstadoEquipo estado = EstadoEquipo::Averiado;
                    gestorIncidencias.getEstadoEquipo(r->getIdEquipo(), estado);
                    std::cout << "No se pudo modificar: equipo en estado "
                              << estadoEquipoToString(estado) << ".\n";
                    break;
                }

                if (gestorReservas.modificarReserva(
                        idReserva, investigador.getIdUsuario(),
                        nuevaFecha, nuevaInicio, nuevaFin,
                        FECHA_ACTUAL, HORA_ACTUAL)) {
                    std::cout << "Reserva " << idReserva
                              << " modificada. La franja anterior ha quedado libre.\n";
                } else {
                    std::cout << "No se pudo modificar (no te pertenece, no esta activa, "
                                 "faltan menos de " << Reserva::HORAS_MINIMAS_CANCELACION
                              << "h, datos/fecha invalidos o franja ocupada).\n";
                }
                break;
            }

            case 3: {
                auto mias = gestorReservas.listarPorUsuario(investigador.getIdUsuario());
                mostrarReservas(mias, "  No tienes reservas registradas.");
                if (mias.empty()) {
                    break;
                }

                int idReserva = -1;
                if (!leerEntero("ID de la reserva a cancelar: ", idReserva)) {
                    return;
                }

                if (gestorReservas.cancelarReserva(
                        idReserva, investigador.getIdUsuario(),
                        FECHA_ACTUAL, HORA_ACTUAL)) {
                    std::cout << "Reserva " << idReserva
                              << " cancelada. La franja vuelve a estar disponible inmediatamente.\n";
                } else {
                    std::cout << "No se pudo cancelar (no te pertenece, ya no esta activa "
                                 "o faltan menos de " << Reserva::HORAS_MINIMAS_CANCELACION
                              << "h para el inicio).\n";
                }
                break;
            }

            case 4: {
                int idEquipo = 0;
                std::string fecha;
                int inicio = 0;
                int fin = 0;
                if (!leerEntero("ID de equipo: ", idEquipo) ||
                    !leerLinea("Fecha (AAAA-MM-DD): ", fecha) ||
                    !leerEntero("Hora de inicio (0-23): ", inicio) ||
                    !leerEntero("Hora de fin (1-24): ", fin)) {
                    return;
                }

                EstadoEquipo estado = EstadoEquipo::BajaDefinitiva;
                if (!gestorIncidencias.getEstadoEquipo(idEquipo, estado)) {
                    std::cout << "Franja NO disponible: equipo inexistente.\n";
                } else if (estado != EstadoEquipo::Disponible) {
                    std::cout << "Franja NO disponible: equipo en estado "
                              << estadoEquipoToString(estado) << " (reservas bloqueadas).\n";
                } else if (gestorIncidencias.puedeReservarEnFranja(
                               gestorReservas, idEquipo, fecha, inicio, fin)) {
                    std::cout << "Franja DISPONIBLE en el catalogo.\n";
                } else {
                    std::cout << "Franja NO disponible (ocupada o datos invalidos).\n";
                }
                break;
            }

            case 5: {
                std::cout << "\nEquipos disponibles en el laboratorio:\n";
                mostrarEquipos(gestorIncidencias);

                int idEquipo = 0;
                std::string descripcion;
                if (!leerEntero("ID del equipo averiado: ", idEquipo) ||
                    !leerLinea("Descripcion del fallo: ", descripcion)) {
                    return;
                }

                std::size_t canceladas = 0;
                const int idParte = gestorIncidencias.abrirIncidencia(
                    investigador.getIdUsuario(),
                    idEquipo,
                    FECHA_ACTUAL,
                    descripcion,
                    &gestorReservas,
                    HORA_ACTUAL,
                    &canceladas);

                if (idParte > 0) {
                    std::cout << "Parte de incidencia #" << idParte << " registrado.\n"
                              << "El equipo " << idEquipo
                              << " ha pasado a estado Averiado y bloquea futuras reservas.\n"
                              << "Reservas futuras canceladas automaticamente: "
                              << canceladas << ".\n";
                } else {
                    std::cout << "No se pudo abrir la incidencia (equipo inexistente o en baja definitiva, "
                                 "o descripcion vacia).\n";
                }
                break;
            }

            case 6:
                std::cout << "\nCatalogo de equipos:\n";
                mostrarEquipos(gestorIncidencias);
                break;

            case 7:
                std::cout << "\nPartes de incidencia:\n";
                mostrarIncidencias(gestorIncidencias.listarTodas());
                break;

            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
    }
}

}  // namespace

int main() {
    GestorUsuarios gestorUsuarios;
    GestorReservas gestorReservas;
    GestorIncidencias gestorIncidencias;
    cargarDatosPrueba(gestorUsuarios, gestorReservas, gestorIncidencias);

    std::cout << "==============================================\n"
              << "  Sistema de Reservas de Equipos CICT (UCO)\n"
              << "==============================================\n"
              << "Cuentas de prueba:\n"
              << "  Admin:        admin@uco.es / admin123\n"
              << "  Pendientes:   laura.gomez@uco.es, carlos.ruiz@biotech.es, marta.lopez@uco.es (clave: 1234)\n"
              << "  Aprobados:    ana.torres@uco.es, diego.perez@empresa.es (clave: 1234)\n";

    while (true) {
        std::cout << "\n=== Menu Principal ===\n"
                  << "1. Iniciar sesion\n"
                  << "0. Salir\n";

        int opcion = -1;
        if (!leerEntero("Opcion: ", opcion) || opcion == 0) {
            std::cout << "Saliendo del sistema.\n";
            break;
        }

        if (opcion == 1) {
            std::string correo;
            std::string contrasena;
            if (!leerLinea("Correo: ", correo) ||
                !leerLinea("Contrasena: ", contrasena)) {
                break;
            }

            Usuario* usuario = gestorUsuarios.autenticar(correo, contrasena);
            if (usuario == nullptr) {
                std::cout << "Acceso denegado: credenciales incorrectas o cuenta no aprobada.\n";
                continue;
            }

            if (const auto* admin = dynamic_cast<const Administrador*>(usuario)) {
                panelAdministrador(*admin, gestorUsuarios);
            } else if (const auto* inv = dynamic_cast<const Investigador*>(usuario)) {
                panelInvestigador(*inv, gestorReservas, gestorIncidencias);
            }
        } else {
            std::cout << "Opcion no valida.\n";
        }
    }

    return 0;
}