#include "InformesFacturacion.h"
#include <iomanip>
#include <sstream>

namespace hu11 {
std::string generarCSV(const GestorReservas& gestorRes,
                       const CatalogoEquipos& catalogo,
                       const std::vector<std::unique_ptr<cict::Usuario>>& usuarios,
                       const std::string& fechaInicio,
                       const std::string& fechaFin,
                       const std::string& filtroEntidad,
                       float* totalOut) {
    std::ostringstream csv;
    csv << "Reserva;Fecha;Equipo;Usuario;Entidad;Horas_Reales;Total_EUR\n";
    float total = 0.0f;

    for (const auto& r : gestorRes.listarTodas()) {
        if (!r.sesion.finalizada) continue;
        if (!fechaInicio.empty() && r.fecha < fechaInicio) continue;
        if (!fechaFin.empty() && r.fecha > fechaFin) continue;
        const cict::Usuario* usr = nullptr;
        for (const auto& u : usuarios) {
            if (u->id == r.idUsuario) {
                usr = u.get();
                break;
            }
        }
        const Equipo* eq = catalogo.buscarPorId(r.idEquipo);
        if (usr == nullptr || eq == nullptr) continue;
        if (!filtroEntidad.empty() && filtroEntidad != "TODOS" && usr->tipo() != filtroEntidad) continue;

        float horas = r.sesion.horasReales();
        float coste = horas * eq->getDatos().costeHora;
        total += coste;

        csv << r.id << ";" << r.fecha << ";" << eq->getDatos().nombre << ";"
            << usr->nombre << ";" << usr->tipo() << ";"
            << std::fixed << std::setprecision(2) << horas << ";"
            << std::fixed << std::setprecision(2) << coste << "\n";
    }
    if (totalOut != nullptr) *totalOut = total;
    return csv.str();
}
}  // namespace hu11
