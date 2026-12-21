#ifndef ESTADOEQUIPO_H
#define ESTADOEQUIPO_H

#include <string>

enum class EstadoEquipo {
    Disponible,
    Mantenimiento,
    Averiado,
    BajaDefinitiva
};

inline std::string estadoEquipoToString(EstadoEquipo estado) {
    switch (estado) {
        case EstadoEquipo::Disponible:     return "Disponible";
        case EstadoEquipo::Mantenimiento:  return "Mantenimiento";
        case EstadoEquipo::Averiado:       return "Averiado";
        case EstadoEquipo::BajaDefinitiva: return "Baja definitiva";
    }
    return "Desconocido";
}

#endif
