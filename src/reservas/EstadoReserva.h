#ifndef ESTADORESERVA_H
#define ESTADORESERVA_H

#include <string>

enum class EstadoReserva {
    Activa,
    Cancelada,
    Finalizada
};

inline std::string estadoReservaToString(EstadoReserva estado) {
    switch (estado) {
        case EstadoReserva::Activa:     return "Activa";
        case EstadoReserva::Cancelada:  return "Cancelada";
        case EstadoReserva::Finalizada: return "Finalizada";
    }
    return "Desconocido";
}

#endif