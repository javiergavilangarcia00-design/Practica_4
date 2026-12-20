#ifndef RESERVA_H
#define RESERVA_H

#include <string>
#include "EstadoReserva.h"

class Reserva {
private:
    int idReserva_;
    int idUsuario_;
    int idEquipo_;
    std::string fecha_;  // Formato "AAAA-MM-DD"
    int horaInicio_;     // Hora entera en [0, 23]
    int horaFin_;        // Hora entera en [1, 24], mayor que horaInicio_
    bool solicitaTecnico_;
    EstadoReserva estado_;

public:
    static constexpr int HORAS_MINIMAS_CANCELACION = 24;

    Reserva(int idReserva,
            int idUsuario,
            int idEquipo,
            std::string fecha,
            int horaInicio,
            int horaFin,
            bool solicitaTecnico = false,
            EstadoReserva estado = EstadoReserva::Activa);

    int getIdReserva() const;
    int getIdUsuario() const;
    int getIdEquipo() const;
    const std::string& getFecha() const;
    int getHoraInicio() const;
    int getHoraFin() const;
    bool getSolicitaTecnico() const;
    EstadoReserva getEstado() const;

    static bool esFechaValida(const std::string& fecha);
    static bool esFranjaValida(int horaInicio, int horaFin);
    static bool calcularHorasEntre(const std::string& fechaDesde,
                                   int horaDesde,
                                   const std::string& fechaHasta,
                                   int horaHasta,
                                   long long& horasDiferencia);

    bool haySolapamiento(int idEquipo,
                         const std::string& fecha,
                         int horaInicio,
                         int horaFin) const;

    bool puedeCancelar(const std::string& fechaActual,
                       int horaActual,
                       int horasAntelacion = HORAS_MINIMAS_CANCELACION) const;

    bool cancelar(const std::string& fechaActual,
                  int horaActual,
                  int horasAntelacion = HORAS_MINIMAS_CANCELACION);

    bool modificar(const std::string& nuevaFecha,
                   int nuevaHoraInicio,
                   int nuevaHoraFin);
};

#endif