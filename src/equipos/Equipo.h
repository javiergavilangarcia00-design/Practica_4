#ifndef EQUIPO_H
#define EQUIPO_H

#include <string>
#include "EstadoEquipo.h"

// Datos editables de un equipo (alta y modificacion, HU-07).
struct DatosEquipo {
    std::string nombre;
    std::string foto;
    std::string caracteristicas;
    std::string ubicacion;
    bool requiereSupervision = false;  // true = equipo "complejo" (HU-05)
};

class Equipo {
private:
    // Solo el catalogo puede modificar el equipo, para que los cambios de
    // estado pasen siempre por el (y disparen los avisos de HU-13).
    friend class CatalogoEquipos;

    int idEquipo_;
    DatosEquipo datos_;
    EstadoEquipo estado_;

    void actualizar(const DatosEquipo& datos);
    void setEstado(EstadoEquipo nuevoEstado);

public:
    Equipo(int idEquipo, DatosEquipo datos, EstadoEquipo estado = EstadoEquipo::Disponible);

    int getIdEquipo() const;
    const std::string& getNombre() const;
    const std::string& getFoto() const;
    const std::string& getCaracteristicas() const;
    const std::string& getUbicacion() const;
    bool requiereSupervision() const;
    EstadoEquipo getEstado() const;

    // Solo un equipo Disponible admite nuevas reservas.
    bool estaDisponible() const;
};

#endif
