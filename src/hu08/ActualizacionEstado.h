#ifndef HU08_ACTUALIZACION_ESTADO_H
#define HU08_ACTUALIZACION_ESTADO_H

#include "CatalogoEquipos.h"
#include "GestorIncidencias.h"

namespace hu08 {
bool cambiarEstado(CatalogoEquipos& catalogo, GestorIncidencias& gestorInc, int idEquipo, EstadoEquipo nuevoEstado);
}  // namespace hu08
#endif
