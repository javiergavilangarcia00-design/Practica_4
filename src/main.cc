#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Administrador.h"
#include "EstadoCuenta.h"
#include "GestorUsuarios.h"
#include "Investigador.h"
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

void panelInvestigador(const Investigador& investigador) {
    std::cout << "\n--- Panel de Investigador (" << investigador.getNombre() << ") ---\n"
              << "Rol asignado: " << investigador.getRol()
              << " | Prioridad: " << investigador.obtenerPrioridad() << '\n'
              << "(En los Sprints 2 y 3 se conectaran aqui catalogo, reservas e incidencias.)\n";
}

}  // namespace

int main() {
    GestorUsuarios gestor;
    cargarDatosPrueba(gestor);

    std::cout << "==============================================\n"
              << "  Sistema de Reservas de Equipos CICT (UCO)\n"
              << "==============================================\n"
              << "Cuentas de prueba:\n"
              << "  Admin:        admin@uco.es / admin123\n"
              << "  Pendientes:   laura.gomez@uco.es, carlos.ruiz@biotech.es, marta.lopez@uco.es (clave: 1234)\n";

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

            Usuario* usuario = gestor.autenticar(correo, contrasena);
            if (usuario == nullptr) {
                std::cout << "Acceso denegado: credenciales incorrectas o cuenta no aprobada.\n";
                continue;
            }

            if (const auto* admin = dynamic_cast<const Administrador*>(usuario)) {
                panelAdministrador(*admin, gestor);
            } else if (const auto* inv = dynamic_cast<const Investigador*>(usuario)) {
                panelInvestigador(*inv);
            }
            // En siguientes sprints se anadiran los paneles de Tecnico y Responsable Economico.
        } else {
            std::cout << "Opcion no valida.\n";
        }
    }

    return 0;
}