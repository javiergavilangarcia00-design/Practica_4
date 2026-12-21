#ifndef EQUIPO_H
#define EQUIPO_H

#include <string>
#include "EstadoEquipo.h"

struct DatosEquipo {
    std::string nombre;
    std::string modelo;
    std::string ubicacion;
    float costeHora = 0.0f;
    bool requiereSupervision = false;
};

class Equipo {
private:
    int idEquipo_;
    DatosEquipo datos_;
    EstadoEquipo estado_;

public:
    Equipo(int id, const DatosEquipo& datos, EstadoEquipo estado = EstadoEquipo::Disponible)
        : idEquipo_(id), datos_(datos), estado_(estado) {}

    int getIdEquipo() const { return idEquipo_; }
    const DatosEquipo& getDatos() const { return datos_; }
    EstadoEquipo getEstado() const { return estado_; }

    void setEstado(EstadoEquipo estado) { estado_ = estado; }
    void actualizar(const DatosEquipo& datos) { datos_ = datos; }
    bool estaDisponible() const { return estado_ == EstadoEquipo::Disponible; }
};

#endif
