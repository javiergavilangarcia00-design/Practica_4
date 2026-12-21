#ifndef GESTORRESERVASCOMPAT_H
#define GESTORRESERVASCOMPAT_H

#include <string>
#include <vector>
#include "ModelosReserva.h"

class GestorReservas {
private:
    std::vector<cict::Reserva> reservas_;

public:
    void agregarReserva(const cict::Reserva& reserva);
    bool franjaDisponible(int idEquipo, const std::string& fecha, float horaInicio, float horaFin) const;
    bool cancelarReserva(int idReserva, int idUsuario, const std::string& fechaActual, int horaActual, int antelacionMinima);
    bool registrarUsoReal(int idReserva, float inicioReal, float finReal);
    std::vector<cict::Reserva> listarTodas() const;
};

#endif
