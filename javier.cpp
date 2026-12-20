#include "javier.h"
#include <fstream>

// HU-02: Consultar catálogo, ubicación y disponibilidad en fecha
void consultarCatalogo(const std::vector<Equipo>& equipos, const std::vector<Reserva>& reservas) {
    std::string filtro, fecha;
    std::cout << "\n--- CATALOGO DE EQUIPOS (HU-02) ---\n";
    std::cout << "Filtrar por nombre/ubicacion (* para todos): ";
    std::cin >> filtro;
    std::cout << "Fecha a consultar (AAAA-MM-DD): ";
    std::cin >> fecha;

    for (size_t i = 0; i < equipos.size(); ++i) {
        const Equipo& eq = equipos[i];
        if (filtro != "*" && eq.nombre.find(filtro) == std::string::npos &&
            eq.ubicacion.find(filtro) == std::string::npos) {
            continue;
        }
        std::cout << "\n[" << eq.id << "] " << eq.nombre << " | Ubicacion: " << eq.ubicacion
                  << " | Coste: " << eq.costeHora << " EUR/h | Estado: "
                  << (eq.disponible ? "Disponible" : "No disponible") << "\n";

        for (size_t j = 0; j < reservas.size(); ++j) {
            const Reserva& r = reservas[j];
            if (r.activa && r.idEquipo == eq.id && r.fecha == fecha) {
                std::cout << "   -> Ocupado de " << r.horaInicio << "h a " << r.horaFin
                          << "h (Reserva #" << r.id << ")\n";
            }
        }
    }
}

// HU-03: Reservar equipo aplicando prioridad UCO > Externo
void reservarEquipo(Usuario* inv, const std::vector<Equipo>& equipos,
                    std::vector<Reserva>& reservas, const std::vector<Usuario*>& usuarios) {
    int idEq;
    std::string fecha;
    float ini, fin;

    std::cout << "\n--- NUEVA RESERVA (HU-03) ---\n";
    std::cout << "ID equipo: ";
    std::cin >> idEq;
    std::cout << "Fecha (AAAA-MM-DD): ";
    std::cin >> fecha;
    std::cout << "Hora inicio y hora fin (ej. 10 12): ";
    std::cin >> ini >> fin;

    bool existe = false;
    for (size_t i = 0; i < equipos.size(); ++i) {
        if (equipos[i].id == idEq) {
            if (!equipos[i].disponible) {
                std::cout << "Error: El equipo no esta disponible.\n";
                return;
            }
            existe = true;
        }
    }
    if (!existe || fin <= ini) {
        std::cout << "Error: Datos de equipo u horario no validos.\n";
        return;
    }

    // Comprobar conflictos y aplicar prioridad (RF-04)
    for (size_t i = 0; i < reservas.size(); ++i) {
        Reserva& r = reservas[i];
        if (r.solapa(idEq, fecha, ini, fin)) {
            int prioActual = 0;
            for (size_t j = 0; j < usuarios.size(); ++j) {
                if (usuarios[j]->id == r.idUsuario) {
                    prioActual = usuarios[j]->prioridad();
                }
            }

            if (inv->prioridad() > prioActual) {
                r.activa = false; // El investigador UCO desplaza al externo
                std::cout << "[Prioridad UCO] Se ha cancelado la reserva externa #" << r.id << ".\n";
            } else {
                std::cout << "Error: Franja ocupada por una reserva de igual o mayor prioridad.\n";
                return;
            }
        }
    }

    int nuevoId = static_cast<int>(reservas.size()) + 1;
    reservas.push_back(Reserva(nuevoId, inv->id, idEq, fecha, ini, fin));
    std::cout << "Reserva #" << nuevoId << " confirmada.\n";
}

// HU-09: Confirmar inicio y fin de uso real presencial
void registrarUsoReal(std::vector<Reserva>& reservas) {
    std::cout << "\n--- CONFIRMAR USO REAL PRESENCIAL (HU-09) ---\n";
    for (size_t i = 0; i < reservas.size(); ++i) {
        if (reservas[i].activa) {
            std::cout << "Reserva #" << reservas[i].id << " | Equipo ID: " << reservas[i].idEquipo
                      << " | Fecha: " << reservas[i].fecha
                      << " (" << reservas[i].horaInicio << "-" << reservas[i].horaFin << "h)\n";
        }
    }

    int idRes;
    std::cout << "ID de reserva a registrar: ";
    std::cin >> idRes;

    for (size_t i = 0; i < reservas.size(); ++i) {
        Reserva& r = reservas[i];
        if (r.id == idRes && r.activa) {
            std::cout << "Hora real inicio y fin (ej. 10.0 11.5): ";
            std::cin >> r.sesion.inicioReal >> r.sesion.finReal;
            if (r.sesion.finReal > r.sesion.inicioReal) {
                r.sesion.finalizada = true;
                r.activa = false;
                std::cout << "Uso registrado: " << r.sesion.horasReales() << " horas reales.\n";
            } else {
                std::cout << "Error: La hora de fin debe ser mayor que la de inicio.\n";
            }
            return;
        }
    }
    std::cout << "Reserva no encontrada.\n";
}

// HU-11: Generar y exportar informe de uso a CSV
void generarInformeCSV(const std::vector<Reserva>& reservas, const std::vector<Equipo>& equipos,
                       const std::vector<Usuario*>& usuarios) {
    std::string fIni, fFin, filtroTipo;
    std::cout << "\n--- INFORME DE FACTURACION (HU-11) ---\n";
    std::cout << "Fecha inicio y fin (ej. 2026-12-01 2026-12-31): ";
    std::cin >> fIni >> fFin;
    std::cout << "Entidad (UCO / Externo / TODOS): ";
    std::cin >> filtroTipo;

    std::ofstream csv("informe_uso.csv");
    csv << "Reserva;Fecha;Equipo;Usuario;Entidad;Horas_Reales;Total_EUR\n";

    float totalGlobal = 0.0f;
    for (size_t i = 0; i < reservas.size(); ++i) {
        const Reserva& r = reservas[i];
        if (!r.sesion.finalizada || r.fecha < fIni || r.fecha > fFin) continue;

        const Usuario* usr = NULL;
        const Equipo* eq = NULL;
        for (size_t j = 0; j < usuarios.size(); ++j) {
            if (usuarios[j]->id == r.idUsuario) usr = usuarios[j];
        }
        for (size_t j = 0; j < equipos.size(); ++j) {
            if (equipos[j].id == r.idEquipo) eq = &equipos[j];
        }
        if (!usr || !eq) continue;

        if (filtroTipo != "TODOS" && usr->tipo() != filtroTipo) continue;

        float horas = r.sesion.horasReales();
        float coste = horas * eq->costeHora;
        totalGlobal += coste;

        std::cout << "Reserva #" << r.id << " | " << eq->nombre << " | " << usr->nombre
                  << " (" << usr->tipo() << ") | " << horas << "h -> " << coste << " EUR\n";
        csv << r.id << ";" << r.fecha << ";" << eq->nombre << ";" << usr->nombre << ";"
            << usr->tipo() << ";" << horas << ";" << coste << "\n";
    }

    std::cout << "TOTAL FACTURADO: " << totalGlobal << " EUR (exportado a informe_uso.csv)\n";
}

// Programa principal para probar tu rama
int main() {
    InvestigadorUCO uco(1, "Jesus", "Dpto. Informatica");
    InvestigadorExterno ext(2, "Laura", "BioTech S.L.");

    std::vector<Usuario*> usuarios;
    usuarios.push_back(&uco);
    usuarios.push_back(&ext);

    std::vector<Equipo> equipos;
    equipos.push_back(Equipo(1, "Microscopio", "Rabanales-C3", true, 45.0f));
    equipos.push_back(Equipo(2, "Espectrometro", "Marie-Curie", true, 60.0f));

    // Reserva inicial externa (desplazable por UCO) y una sesión ya finalizada para el informe
    std::vector<Reserva> reservas;
    reservas.push_back(Reserva(1, 2, 1, "2026-12-15", 10.0f, 12.0f, true));
    reservas.push_back(Reserva(2, 1, 2, "2026-12-10", 9.0f, 12.0f, false, SesionUso(9.0f, 11.5f, true)));

    int op = -1;
    while (op != 0) {
        std::cout << "\n1. Catalogo (HU-02)\n2. Reservar UCO (HU-03)\n3. Reservar Externo (HU-03)\n"
                  << "4. Uso real (HU-09)\n5. Informe CSV (HU-11)\n0. Salir\nOpcion: ";
        std::cin >> op;

        if (op == 1) consultarCatalogo(equipos, reservas);
        else if (op == 2) reservarEquipo(&uco, equipos, reservas, usuarios);
        else if (op == 3) reservarEquipo(&ext, equipos, reservas, usuarios);
        else if (op == 4) registrarUsoReal(reservas);
        else if (op == 5) generarInformeCSV(reservas, equipos, usuarios);
    }
    return 0;
}