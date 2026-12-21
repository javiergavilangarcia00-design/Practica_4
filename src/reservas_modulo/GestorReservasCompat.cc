#include "GestorReservasCompat.h"

void GestorReservas::agregarReserva(const cict::Reserva& reserva) {
    reservas_.push_back(reserva);
}

bool GestorReservas::franjaDisponible(int idEquipo, const std::string& fecha, float horaInicio, float horaFin) const {
    for (const auto& r : reservas_) {
        if (r.solapa(idEquipo, fecha, horaInicio, horaFin)) {
            return false;
        }
    }
    return true;
}

bool GestorReservas::cancelarReserva(int idReserva, int, const std::string&, int, int) {
    for (auto& r : reservas_) {
        if (r.id == idReserva && r.activa) {
            r.activa = false;
            return true;
        }
    }
    return false;
}

bool GestorReservas::registrarUsoReal(int idReserva, float inicioReal, float finReal) {
    if (finReal <= inicioReal) return false;
    for (auto& r : reservas_) {
        if (r.id == idReserva && r.activa) {
            r.sesion = cict::SesionUso(inicioReal, finReal, true);
            r.activa = false;
            return true;
        }
    }
    return false;
}

std::vector<cict::Reserva> GestorReservas::listarTodas() const {
    return reservas_;
}
