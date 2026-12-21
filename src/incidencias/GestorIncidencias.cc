#include "GestorIncidencias.h"
#include <cctype>
#include "GestorReservasCompat.h"
#include "ModelosReserva.h"

namespace {

bool esTextoEnBlanco(const std::string& texto) {
    for (unsigned char c : texto) {
        if (!std::isspace(c)) return false;
    }
    return true;
}

}  // namespace

bool GestorIncidencias::registrarEquipo(int idEquipo, const std::string& nombre, EstadoEquipo estado) {
    if (idEquipo <= 0 || esTextoEnBlanco(nombre) || existeEquipo(idEquipo)) return false;
    equipos_.emplace(idEquipo, InfoEquipo{idEquipo, nombre, estado});
    return true;
}

bool GestorIncidencias::existeEquipo(int idEquipo) const {
    return equipos_.find(idEquipo) != equipos_.end();
}

bool GestorIncidencias::getEstadoEquipo(int idEquipo, EstadoEquipo& salida) const {
    auto it = equipos_.find(idEquipo);
    if (it == equipos_.end()) return false;
    salida = it->second.estado;
    return true;
}

bool GestorIncidencias::setEstadoEquipo(int idEquipo, EstadoEquipo nuevoEstado) {
    auto it = equipos_.find(idEquipo);
    if (it == equipos_.end()) return false;
    it->second.estado = nuevoEstado;
    return true;
}

bool GestorIncidencias::equipoReservable(int idEquipo) const {
    EstadoEquipo estado = EstadoEquipo::BajaDefinitiva;
    return getEstadoEquipo(idEquipo, estado) && estado == EstadoEquipo::Disponible;
}

bool GestorIncidencias::puedeReservarEnFranja(const GestorReservas& gestorReservas,
                                              int idEquipo,
                                              const std::string& fecha,
                                              int horaInicio,
                                              int horaFin) const {
    if (!equipoReservable(idEquipo)) return false;
    return gestorReservas.franjaDisponible(idEquipo, fecha, static_cast<float>(horaInicio), static_cast<float>(horaFin));
}

int GestorIncidencias::abrirIncidencia(int idUsuario,
                                        int idEquipo,
                                        const std::string& fechaReporte,
                                        const std::string& descripcion,
                                        GestorReservas* gestorReservas,
                                        int horaReporte,
                                        std::size_t* reservasCanceladas) {
    if (reservasCanceladas != nullptr) *reservasCanceladas = 0;
    if (idUsuario <= 0 || esTextoEnBlanco(descripcion)) return -1;
    if (!cict::Reserva::esFechaValida(fechaReporte) || horaReporte < 0 || horaReporte > 23) return -1;
    auto itEquipo = equipos_.find(idEquipo);
    if (itEquipo == equipos_.end() || itEquipo->second.estado == EstadoEquipo::BajaDefinitiva) return -1;

    const int idAsignado = siguienteIdIncidencia_++;
    incidencias_.emplace_back(idAsignado, idUsuario, idEquipo, fechaReporte, descripcion, "", true);
    itEquipo->second.estado = EstadoEquipo::Averiado;

    std::size_t canceladas = 0;
    if (gestorReservas != nullptr) {
        const auto todas = gestorReservas->listarTodas();
        for (const auto& reserva : todas) {
            if (reserva.activa && reserva.idEquipo == idEquipo) {
                if (gestorReservas->cancelarReserva(reserva.id, reserva.idUsuario, fechaReporte, horaReporte, 0)) {
                    ++canceladas;
                }
            }
        }
    }

    if (reservasCanceladas != nullptr) *reservasCanceladas = canceladas;
    return idAsignado;
}

bool GestorIncidencias::cerrarIncidencia(int idIncidencia, const std::string& resolucion, bool bajaDefinitiva) {
    if (esTextoEnBlanco(resolucion)) return false;
    for (auto& inc : incidencias_) {
        if (inc.getIdIncidencia() == idIncidencia && inc.estaAbierta()) {
            inc.cerrar(resolucion);
            auto itEquipo = equipos_.find(inc.getIdEquipo());
            if (itEquipo != equipos_.end()) {
                itEquipo->second.estado = bajaDefinitiva ? EstadoEquipo::BajaDefinitiva : EstadoEquipo::Disponible;
            }
            return true;
        }
    }
    return false;
}

const Incidencia* GestorIncidencias::buscarPorId(int idIncidencia) const {
    for (const auto& inc : incidencias_) {
        if (inc.getIdIncidencia() == idIncidencia) return &inc;
    }
    return nullptr;
}

bool GestorIncidencias::tieneIncidenciaAbierta(int idEquipo) const {
    for (const auto& inc : incidencias_) {
        if (inc.getIdEquipo() == idEquipo && inc.estaAbierta()) return true;
    }
    return false;
}

std::vector<InfoEquipo> GestorIncidencias::listarEquipos() const {
    std::vector<InfoEquipo> resultado;
    for (const auto& par : equipos_) resultado.push_back(par.second);
    return resultado;
}

std::vector<Incidencia> GestorIncidencias::listarTodas() const { return incidencias_; }

std::vector<Incidencia> GestorIncidencias::listarAbiertas() const {
    std::vector<Incidencia> resultado;
    for (const auto& inc : incidencias_) {
        if (inc.estaAbierta()) resultado.push_back(inc);
    }
    return resultado;
}

std::vector<Incidencia> GestorIncidencias::listarPorEquipo(int idEquipo) const {
    std::vector<Incidencia> resultado;
    for (const auto& inc : incidencias_) {
        if (inc.getIdEquipo() == idEquipo) resultado.push_back(inc);
    }
    return resultado;
}

std::size_t GestorIncidencias::getTotalIncidencias() const { return incidencias_.size(); }
