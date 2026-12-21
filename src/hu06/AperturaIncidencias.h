#ifndef HU06_APERTURA_INCIDENCIAS_H
#define HU06_APERTURA_INCIDENCIAS_H

#include <cstddef>
#include <string>
#include "CatalogoEquipos.h"
#include "GestorIncidencias.h"
#include "GestorReservasCompat.h"

namespace hu06 {
int reportar(int idUsuario, int idEquipo, const std::string& fecha, int hora,
             const std::string& descripcion, CatalogoEquipos& catalogo,
             GestorIncidencias& gestorInc, GestorReservas& gestorRes,
             std::size_t* canceladas);
}  // namespace hu06
#endif
