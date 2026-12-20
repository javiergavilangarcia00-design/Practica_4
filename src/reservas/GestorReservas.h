#ifndef GESTORRESERVAS_H
#define GESTORRESERVAS_H

#include <cstddef>
#include <string>
#include <vector>
#include "Reserva.h"

class GestorReservas {
private:
    std::vector<Reserva> reservas_;

public:
    bool agregarReserva(const Reserva& reserva);

    Reserva* buscarPorId(int idReserva);
    const Reserva* buscarPorId(int idReserva) const;

    bool franjaDisponible(int idEquipo,
                          const std::string& fecha,
                          int horaInicio,
                          int horaFin,
                          int idReservaExcluir = -1) const;

    bool cancelarReserva(int idReserva,
                         int idUsuarioSolicitante,
                         const std::string& fechaActual,
                         int horaActual,
                         int horasAntelacion = Reserva::HORAS_MINIMAS_CANCELACION);

    bool modificarReserva(int idReserva,
                          int idUsuarioSolicitante,
                          const std::string& nuevaFecha,
                          int nuevaHoraInicio,
                          int nuevaHoraFin,
                          const std::string& fechaActual,
                          int horaActual,
                          int horasAntelacion = Reserva::HORAS_MINIMAS_CANCELACION);

    std::vector<Reserva> listarPorUsuario(int idUsuario) const;
    std::vector<Reserva> listarTodas() const;
    std::size_t getTotalReservas() const;
};

#endif

