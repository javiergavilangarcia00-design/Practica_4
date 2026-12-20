#ifndef DATOSPRUEBA_H
#define DATOSPRUEBA_H

#include <string>

#include "Equipo.h"

inline DatosEquipo datosEquipoSimple(const std::string& nombre = "Centrifuga") {
    return {nombre, "centrifuga.png", "Hasta 5000 rpm", "Laboratorio 1", false};
}

inline DatosEquipo datosEquipoComplejo(const std::string& nombre = "Microscopio electronico") {
    return {nombre, "microscopio.png", "Alta resolucion", "Laboratorio 2", true};
}

#endif
