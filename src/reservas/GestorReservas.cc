#include "GestorReservas.h"

bool GestorReservas::agregarReserva(const Reserva& reserva) {
    if (buscarPorId(reserva.getIdReserva()) != nullptr) {
        return false;
    }
    if (!Reserva::esFechaValida(reserva.getFecha()) ||
        !Reserva::esFranjaValida(reserva.getHoraInicio(), reserva.getHoraFin())) {
        return false;
    }
    if (reserva.getEstado() == EstadoReserva::Activa &&
        !franjaDisponible(reserva.getIdEquipo(),
                          reserva.getFecha(),
                          reserva.getHoraInicio(),
                          reserva.getHoraFin())) {
        return false;
    }
    reservas_.push_back(reserva);
    return true;
}

Reserva* GestorReservas::buscarPorId(int idReserva) {
    for (auto& reserva : reservas_) {
        if (reserva.getIdReserva() == idReserva) {
            return &reserva;
        }
    }
    return nullptr;
}

const Reserva* GestorReservas::buscarPorId(int idReserva) const {
    for (const auto& reserva : reservas_) {
        if (reserva.getIdReserva() == idReserva) {
            return &reserva;
        }
    }
    return nullptr;
}

bool GestorReservas::franjaDisponible(int idEquipo,
                                      const std::string& fecha,
                                      int horaInicio,
                                      int horaFin,
                                      int idReservaExcluir) const {
    if (!Reserva::esFechaValida(fecha) || !Reserva::esFranjaValida(horaInicio, horaFin)) {
        return false;
    }
    for (const auto& reserva : reservas_) {
        if (reserva.getIdReserva() == idReservaExcluir) {
            continue;
        }
        if (reserva.haySolapamiento(idEquipo, fecha, horaInicio, horaFin)) {
            return false;
        }
    }
    return true;
}

bool GestorReservas::cancelarReserva(int idReserva,
                                     int idUsuarioSolicitante,
                                     const std::string& fechaActual,
                                     int horaActual,
                                     int horasAntelacion) {
    Reserva* reserva = buscarPorId(idReserva);
    if (reserva == nullptr || reserva->getIdUsuario() != idUsuarioSolicitante) {
        return false;
    }
    return reserva->cancelar(fechaActual, horaActual, horasAntelacion);
}

bool GestorReservas::modificarReserva(int idReserva,
                                      int idUsuarioSolicitante,
                                      const std::string& nuevaFecha,
                                      int nuevaHoraInicio,
                                      int nuevaHoraFin,
                                      const std::string& fechaActual,
                                      int horaActual,
                                      int horasAntelacion) {
    Reserva* reserva = buscarPorId(idReserva);
    if (reserva == nullptr || reserva->getIdUsuario() != idUsuarioSolicitante) {
        return false;
    }
    if (!reserva->puedeCancelar(fechaActual, horaActual, horasAntelacion)) {
        return false;
    }
    if (!Reserva::esFechaValida(nuevaFecha) ||
        !Reserva::esFranjaValida(nuevaHoraInicio, nuevaHoraFin)) {
        return false;
    }
    long long horasHastaNueva = 0;
    if (!Reserva::calcularHorasEntre(fechaActual, horaActual,
                                     nuevaFecha, nuevaHoraInicio,
                                     horasHastaNueva) ||
        horasHastaNueva <= 0) {
        return false;
    }
    if (!franjaDisponible(reserva->getIdEquipo(),
                          nuevaFecha,
                          nuevaHoraInicio,
                          nuevaHoraFin,
                          idReserva)) {
        return false;
    }
    return reserva->modificar(nuevaFecha, nuevaHoraInicio, nuevaHoraFin);
}

std::vector<Reserva> GestorReservas::listarPorUsuario(int idUsuario) const {
    std::vector<Reserva> resultado;
    for (const auto& reserva : reservas_) {
        if (reserva.getIdUsuario() == idUsuario) {
            resultado.push_back(reserva);
        }
    }
    return resultado;
}

std::vector<Reserva> GestorReservas::listarTodas() const {
    return reservas_;
}

std::size_t GestorReservas::getTotalReservas() const {
    return reservas_.size();
}