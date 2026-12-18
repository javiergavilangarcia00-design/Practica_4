#ifndef ESTADOCUENTA_H
#define ESTADOCUENTA_H

#include <string>

enum class EstadoCuenta {
    Pendiente,
    Aprobado,
    Rechazado
};

inline std::string estadoCuentaToString(EstadoCuenta estado) {
    switch (estado) {
        case EstadoCuenta::Pendiente: return "Pendiente";
        case EstadoCuenta::Aprobado:  return "Aprobado";
        case EstadoCuenta::Rechazado: return "Rechazado";
    }
    return "Desconocido";
}

#endif