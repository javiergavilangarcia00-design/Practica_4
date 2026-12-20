#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Administrador.h"
#include "EstadoCuenta.h"
#include "GestorUsuarios.h"
#include "CatalogoEquipos.h"
#include "GestorIncidencias.h"
#include "GestorReservas.h"
#include "Investigador.h"
#include "Notificador.h"
#include "ServicioCatalogo.h"
#include "ServicioEstadoEquipos.h"
#include "ServicioIncidencias.h"
#include "ServicioNotificaciones.h"
#include "ServicioRegistro.h"
#include "ServicioSupervision.h"
#include "Tecnico.h"
#include "Texto.h"
#include "Usuario.h"

namespace {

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

bool leerSiNo(const std::string& mensaje, bool& valor) {
    while (true) {
        std::string entrada;
        if (!leerLinea(mensaje + " (s/n): ", entrada)) {
            return false;
        }
        entrada = texto::recortar(entrada);
        if (entrada == "s" || entrada == "S") {
            valor = true;
            return true;
        }
        if (entrada == "n" || entrada == "N") {
            valor = false;
            return true;
        }
        std::cout << "Responde s o n.\n";
    }
}

// Agrupa los modulos de cada historia de usuario que usan los paneles.
struct Contexto {
    GestorUsuarios& usuarios;
    CatalogoEquipos& catalogo;
    GestorReservas& reservas;
    GestorIncidencias& incidencias;
    ServicioSupervision& supervision;      // HU-05
    ServicioCatalogo& gestionCatalogo;     // HU-07
    ServicioEstadoEquipos& estados;        // HU-08
    ServicioIncidencias& cierreIncidencias; // HU-10
};

void cargarDatosPrueba(GestorUsuarios& gestor) {
    gestor.agregarUsuario(std::make_unique<Administrador>(
        1, "Angel Ordonez", "12345678A", "admin@uco.es", "CICT UCO", "admin123"));

    gestor.agregarUsuario(std::make_unique<Investigador>(
        2, "Laura Gomez", "23456789B", "laura.gomez@uco.es",
        "Dpto. Informatica", "1234", TipoInvestigador::UCO, "",
        EstadoCuenta::Pendiente));

    gestor.agregarUsuario(std::make_unique<Investigador>(
        3, "Carlos Ruiz", "34567890C", "carlos.ruiz@biotech.es",
        "BioTech Sur", "1234", TipoInvestigador::Externo, "BioTech Sur",
        EstadoCuenta::Pendiente));

    gestor.agregarUsuario(std::make_unique<Investigador>(
        4, "Marta Lopez", "45678901D", "marta.lopez@uco.es",
        "Dpto. Quimica", "1234", TipoInvestigador::UCO, "",
        EstadoCuenta::Pendiente));

    gestor.agregarUsuario(std::make_unique<Tecnico>(
        5, "Ana Torres", "56789012E", "tecnico@uco.es", "CICT UCO", "tecnico123"));

    gestor.agregarUsuario(std::make_unique<Investigador>(
        6, "Pablo Vega", "67890123F", "pablo.vega@uco.es",
        "Dpto. Fisica", "1234", TipoInvestigador::UCO, "",
        EstadoCuenta::Aprobado));
}

void cargarCatalogoPrueba(CatalogoEquipos& catalogo) {
    catalogo.agregarEquipo({"Microscopio electronico", "microscopio.png",
                            "Alta resolucion, 200 kV", "Laboratorio 2", true});
    catalogo.agregarEquipo({"Centrifuga", "centrifuga.png",
                            "Hasta 5000 rpm", "Laboratorio 1", false});
    catalogo.agregarEquipo({"Espectrometro de masas", "espectrometro.png",
                            "Analisis de compuestos organicos", "Laboratorio 3", true},
                           EstadoEquipo::Averiado);
}

// Datos de ejemplo mientras no esten las historias de reserva e incidencias.
void cargarReservasEIncidenciasPrueba(GestorReservas& reservas, GestorIncidencias& incidencias) {
    reservas.registrarReserva(1, 6, "2027-01-15 10:00-12:00");
    incidencias.registrarIncidencia(3, 6, "Error de calibracion al arrancar");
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

void registrarNuevoInvestigador(ServicioRegistro& registro) {
    SolicitudRegistro solicitud;

    std::cout << "\n--- Registro de investigador ---\n";
    if (!leerLinea("Nombre completo: ", solicitud.nombre) ||
        !leerLinea("DNI / Pasaporte: ", solicitud.dniPasaporte) ||
        !leerLinea("Correo institucional o corporativo: ", solicitud.correo) ||
        !leerLinea("Afiliacion (departamento / organizacion): ", solicitud.afiliacion) ||
        !leerLinea("Empresa (solo investigadores externos, Enter si no aplica): ",
                   solicitud.empresa) ||
        !leerLinea("Contrasena: ", solicitud.contrasena)) {
        return;
    }

    int idAsignado = -1;
    const ResultadoRegistro resultado = registro.registrarInvestigador(solicitud, &idAsignado);
    std::cout << resultadoRegistroToString(resultado) << '\n';
    if (resultado == ResultadoRegistro::Exito) {
        std::cout << "ID asignado: " << idAsignado
                  << ". No tendras acceso a las reservas hasta que un administrador autorice tu cuenta.\n";
    }
}

void mostrarEquipo(const Equipo& equipo) {
    std::cout << "  [ID " << equipo.getIdEquipo() << "] " << equipo.getNombre()
              << " | Ubicacion: " << equipo.getUbicacion()
              << " | Estado: " << estadoEquipoToString(equipo.getEstado())
              << " | " << (equipo.requiereSupervision() ? "Complejo" : "Estandar")
              << " | Caracteristicas: " << equipo.getCaracteristicas()
              << " | Foto: " << equipo.getFoto() << '\n';
}

void mostrarCatalogo(const CatalogoEquipos& catalogo) {
    std::cout << "\nCatalogo de equipos:\n";
    const auto equipos = catalogo.listarActivos();
    if (equipos.empty()) {
        std::cout << "  El catalogo esta vacio.\n";
    }
    for (const Equipo* equipo : equipos) {
        mostrarEquipo(*equipo);
    }
}

std::string nombreEquipo(const CatalogoEquipos& catalogo, int idEquipo) {
    const Equipo* equipo = catalogo.buscarPorId(idEquipo);
    return equipo != nullptr ? equipo->getNombre() : "(equipo desconocido)";
}

bool leerCampo(const std::string& mensaje, std::string& campo, bool conservarSiVacio) {
    std::string entrada;
    if (!leerLinea(mensaje, entrada)) {
        return false;
    }
    if (!(conservarSiVacio && texto::recortar(entrada).empty())) {
        campo = entrada;
    }
    return true;
}

// En modificacion, "datos" trae los valores actuales y Enter los conserva.
bool leerDatosEquipo(DatosEquipo& datos, bool modificacion) {
    const std::string pista = modificacion ? " (Enter = mantener)" : "";
    return leerCampo("Nombre" + pista + ": ", datos.nombre, modificacion) &&
           leerCampo("Foto (ruta o URL)" + pista + ": ", datos.foto, modificacion) &&
           leerCampo("Caracteristicas" + pista + ": ", datos.caracteristicas, modificacion) &&
           leerCampo("Ubicacion" + pista + ": ", datos.ubicacion, modificacion) &&
           leerSiNo("Requiere supervision tecnica (equipo complejo)", datos.requiereSupervision);
}

DatosEquipo datosDe(const Equipo& equipo) {
    return {equipo.getNombre(), equipo.getFoto(), equipo.getCaracteristicas(),
            equipo.getUbicacion(), equipo.requiereSupervision()};
}

// HU-07: alta, modificacion y baja de equipos (tecnico o administrador).
void gestionarCatalogo(const Usuario& actor, Contexto& ctx) {
    while (true) {
        std::cout << "\n--- Gestion del catalogo ---\n"
                  << "1. Ver catalogo\n"
                  << "2. Alta de equipo\n"
                  << "3. Modificar equipo\n"
                  << "4. Baja de equipo\n"
                  << "0. Volver\n";

        int opcion = -1;
        if (!leerEntero("Opcion: ", opcion) || opcion == 0) {
            return;
        }

        switch (opcion) {
            case 1:
                mostrarCatalogo(ctx.catalogo);
                break;

            case 2: {
                DatosEquipo datos;
                if (!leerDatosEquipo(datos, false)) {
                    return;
                }
                int id = 0;
                const ResultadoCatalogo resultado = ctx.gestionCatalogo.altaEquipo(actor, datos, &id);
                std::cout << resultadoCatalogoToString(resultado) << '\n';
                if (resultado == ResultadoCatalogo::Exito) {
                    std::cout << "ID asignado: " << id << '\n';
                }
                break;
            }

            case 3: {
                mostrarCatalogo(ctx.catalogo);
                int id = -1;
                if (!leerEntero("ID del equipo a modificar: ", id)) {
                    return;
                }
                const Equipo* equipo = ctx.catalogo.buscarPorId(id);
                if (equipo == nullptr) {
                    std::cout << resultadoCatalogoToString(ResultadoCatalogo::EquipoInexistente) << '\n';
                    break;
                }
                DatosEquipo datos = datosDe(*equipo);
                if (!leerDatosEquipo(datos, true)) {
                    return;
                }
                std::cout << resultadoCatalogoToString(
                                 ctx.gestionCatalogo.modificarEquipo(actor, id, datos)) << '\n';
                break;
            }

            case 4: {
                mostrarCatalogo(ctx.catalogo);
                int id = -1;
                if (!leerEntero("ID del equipo a dar de baja: ", id)) {
                    return;
                }
                std::cout << resultadoCatalogoToString(ctx.gestionCatalogo.bajaEquipo(actor, id)) << '\n';
                break;
            }

            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
    }
}

void mostrarReserva(const Reserva& reserva, const CatalogoEquipos& catalogo) {
    std::cout << "  [Reserva " << reserva.getIdReserva() << "] "
              << nombreEquipo(catalogo, reserva.getIdEquipo())
              << " | Franja: " << reserva.getFranja()
              << " | Estado: " << estadoReservaToString(reserva.getEstado())
              << " | Supervision: ";
    if (reserva.tieneSupervision()) {
        std::cout << "tecnico " << reserva.getIdTecnicoAsignado();
    } else {
        std::cout << "no";
    }
    std::cout << '\n';
}

void mostrarIncidenciasAbiertas(const Contexto& ctx) {
    std::cout << "\nIncidencias abiertas:\n";
    const auto abiertas = ctx.incidencias.listarAbiertas();
    if (abiertas.empty()) {
        std::cout << "  No hay incidencias abiertas.\n";
    }
    for (const Incidencia* incidencia : abiertas) {
        std::cout << "  [Incidencia " << incidencia->getIdIncidencia() << "] Equipo "
                  << incidencia->getIdEquipo() << " ("
                  << nombreEquipo(ctx.catalogo, incidencia->getIdEquipo()) << ") | "
                  << incidencia->getDescripcion() << '\n';
    }
}

void mostrarAvisosSupervision(const Tecnico& tecnico, const Contexto& ctx) {
    std::cout << "\nAvisos de supervision tecnica:\n";
    const auto avisos = ctx.supervision.avisosDeTecnico(tecnico.getIdUsuario());
    if (avisos.empty()) {
        std::cout << "  No tienes avisos pendientes.\n";
    }
    for (const AvisoSupervision& aviso : avisos) {
        const Usuario* investigador = ctx.usuarios.buscarPorId(aviso.idInvestigador);
        const Reserva* reserva = ctx.reservas.buscarPorId(aviso.idReserva);
        std::cout << "  Reserva " << aviso.idReserva << " | "
                  << nombreEquipo(ctx.catalogo, aviso.idEquipo) << " | Investigador: "
                  << (investigador != nullptr ? investigador->getNombre() : "(desconocido)")
                  << " | Franja: " << (reserva != nullptr ? reserva->getFranja() : "-") << '\n';
    }
}

void panelTecnico(const Tecnico& tecnico, Contexto& ctx) {
    while (true) {
        std::cout << "\n--- Panel de Tecnico (" << tecnico.getNombre() << ") ---\n"
                  << "1. Ver catalogo\n"
                  << "2. Gestionar catalogo (alta / modificacion / baja)\n"
                  << "3. Cambiar estado de un equipo (Disponible / Mantenimiento)\n"
                  << "4. Registrar revision periodica\n"
                  << "5. Ver historial de revisiones de un equipo\n"
                  << "6. Ver incidencias abiertas\n"
                  << "7. Cerrar incidencia\n"
                  << "8. Ver avisos de supervision tecnica\n"
                  << "0. Cerrar sesion\n";

        int opcion = -1;
        if (!leerEntero("Opcion: ", opcion) || opcion == 0) {
            return;
        }

        switch (opcion) {
            case 1:
                mostrarCatalogo(ctx.catalogo);
                break;

            case 2:
                gestionarCatalogo(tecnico, ctx);
                break;

            case 3: {
                mostrarCatalogo(ctx.catalogo);
                int id = -1;
                int estado = -1;
                if (!leerEntero("ID del equipo: ", id) ||
                    !leerEntero("Nuevo estado (1. Disponible | 2. Mantenimiento): ", estado)) {
                    return;
                }
                if (estado != 1 && estado != 2) {
                    std::cout << "Estado no valido. Operacion cancelada.\n";
                    break;
                }
                const EstadoEquipo nuevo =
                    (estado == 1) ? EstadoEquipo::Disponible : EstadoEquipo::Mantenimiento;
                std::cout << resultadoEstadoToString(ctx.estados.cambiarEstadoManual(tecnico, id, nuevo))
                          << '\n';
                break;
            }

            case 4: {
                mostrarCatalogo(ctx.catalogo);
                int id = -1;
                std::string fecha;
                std::string observaciones;
                if (!leerEntero("ID del equipo revisado: ", id) ||
                    !leerLinea("Fecha de la revision (AAAA-MM-DD): ", fecha) ||
                    !leerLinea("Observaciones: ", observaciones)) {
                    return;
                }
                std::cout << resultadoEstadoToString(
                                 ctx.estados.registrarRevision(tecnico, id, fecha, observaciones)) << '\n';
                break;
            }

            case 5: {
                int id = -1;
                if (!leerEntero("ID del equipo: ", id)) {
                    return;
                }
                const auto historial = ctx.estados.historialRevisiones(id);
                std::cout << "\nHistorial de revisiones:\n";
                if (historial.empty()) {
                    std::cout << "  Sin revisiones registradas.\n";
                }
                for (const RegistroRevision& revision : historial) {
                    std::cout << "  " << revision.fecha << " | Tecnico " << revision.idTecnico
                              << " | " << revision.observaciones << '\n';
                }
                break;
            }

            case 6:
                mostrarIncidenciasAbiertas(ctx);
                break;

            case 7: {
                mostrarIncidenciasAbiertas(ctx);
                if (ctx.incidencias.listarAbiertas().empty()) {
                    break;
                }
                int id = -1;
                std::string comentario;
                if (!leerEntero("ID de la incidencia a cerrar: ", id) ||
                    !leerLinea("Comentario de resolucion (solucion aplicada): ", comentario)) {
                    return;
                }
                const ResultadoCierre resultado = ctx.cierreIncidencias.cerrarIncidencia(tecnico, id, comentario);
                std::cout << resultadoCierreToString(resultado) << '\n';
                break;
            }

            case 8:
                mostrarAvisosSupervision(tecnico, ctx);
                break;

            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
    }
}

void panelAdministrador(const Administrador& admin, Contexto& ctx) {
    GestorUsuarios& gestor = ctx.usuarios;

    while (true) {
        std::cout << "\n--- Panel de Administrador (" << admin.getNombre() << ") ---\n"
                  << "1. Listar solicitudes pendientes\n"
                  << "2. Aprobar usuario pendiente\n"
                  << "3. Rechazar usuario pendiente\n"
                  << "4. Ver todos los usuarios\n"
                  << "5. Gestionar catalogo de equipos\n"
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

            case 5:
                gestionarCatalogo(admin, ctx);
                break;

            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
    }
}

void panelInvestigador(const Investigador& investigador, Contexto& ctx) {
    while (true) {
        std::cout << "\n--- Panel de Investigador (" << investigador.getNombre() << ") ---\n"
                  << "Rol asignado: " << investigador.getRol()
                  << " | Prioridad: " << investigador.obtenerPrioridad() << '\n'
                  << "1. Ver catalogo de equipos\n"
                  << "2. Solicitar supervision tecnica para una reserva\n"
                  << "0. Cerrar sesion\n"
                  << "(Reservas e incidencias las implementa otro companero.)\n";

        int opcion = -1;
        if (!leerEntero("Opcion: ", opcion) || opcion == 0) {
            return;
        }

        switch (opcion) {
            case 1:
                mostrarCatalogo(ctx.catalogo);
                break;

            case 2: {
                std::cout << "\nTus reservas:\n";
                const auto reservas = ctx.reservas.listarDeInvestigador(investigador.getIdUsuario());
                if (reservas.empty()) {
                    std::cout << "  No tienes reservas.\n";
                    break;
                }
                for (const Reserva* reserva : reservas) {
                    mostrarReserva(*reserva, ctx.catalogo);
                }
                int idReserva = -1;
                if (!leerEntero("ID de la reserva: ", idReserva)) {
                    return;
                }
                std::cout << resultadoSupervisionToString(
                                 ctx.supervision.solicitarSupervision(investigador, idReserva)) << '\n';
                break;
            }

            default:
                std::cout << "Opcion no valida.\n";
                break;
        }
    }
}

}  // namespace

int main() {
    GestorUsuarios gestor;
    CatalogoEquipos catalogo;
    GestorReservas reservas;
    GestorIncidencias incidencias;
    cargarDatosPrueba(gestor);
    cargarCatalogoPrueba(catalogo);
    cargarReservasEIncidenciasPrueba(reservas, incidencias);

    NotificadorSimulado notificador(&std::cout);
    ServicioNotificaciones notificaciones(notificador, gestor, reservas, catalogo);  // HU-13

    ServicioRegistro registro(gestor);                         // HU-01
    ServicioSupervision supervision(reservas, catalogo, gestor); // HU-05
    ServicioCatalogo gestionCatalogo(catalogo, reservas);      // HU-07
    ServicioEstadoEquipos estados(catalogo);                   // HU-08
    ServicioIncidencias cierreIncidencias(incidencias, catalogo); // HU-10
    Contexto ctx{gestor, catalogo, reservas, incidencias, supervision,
                 gestionCatalogo, estados, cierreIncidencias};

    std::cout << "==============================================\n"
              << "  Sistema de Reservas de Equipos CICT (UCO)\n"
              << "==============================================\n"
              << "Cuentas de prueba:\n"
              << "  Admin:        admin@uco.es / admin123\n"
              << "  Tecnico:      tecnico@uco.es / tecnico123\n"
              << "  Investigador: pablo.vega@uco.es / 1234 (aprobado, con la reserva 1 del microscopio)\n"
              << "  Datos de ejemplo: incidencia 1 abierta sobre el espectrometro (averiado)\n"
              << "  Pendientes:   laura.gomez@uco.es, carlos.ruiz@biotech.es, marta.lopez@uco.es (clave: 1234)\n";

    while (true) {
        std::cout << "\n=== Menu Principal ===\n"
                  << "1. Iniciar sesion\n"
                  << "2. Registrarse como investigador\n"
                  << "0. Salir\n";

        int opcion = -1;
        if (!leerEntero("Opcion: ", opcion) || opcion == 0) {
            std::cout << "Saliendo del sistema.\n";
            break;
        }

        if (opcion == 2) {
            registrarNuevoInvestigador(registro);
        } else if (opcion == 1) {
            std::string correo;
            std::string contrasena;
            if (!leerLinea("Correo: ", correo) ||
                !leerLinea("Contrasena: ", contrasena)) {
                break;
            }

            Usuario* usuario = gestor.autenticar(correo, contrasena);
            if (usuario == nullptr) {
                std::cout << "Acceso denegado: credenciales incorrectas o cuenta no aprobada.\n";
                continue;
            }

            if (const auto* admin = dynamic_cast<const Administrador*>(usuario)) {
                panelAdministrador(*admin, ctx);
            } else if (const auto* tecnico = dynamic_cast<const Tecnico*>(usuario)) {
                panelTecnico(*tecnico, ctx);
            } else if (const auto* inv = dynamic_cast<const Investigador*>(usuario)) {
                panelInvestigador(*inv, ctx);
            }
            // En siguientes sprints se anadira el panel de Responsable Economico.
        } else {
            std::cout << "Opcion no valida.\n";
        }
    }

    return 0;
}