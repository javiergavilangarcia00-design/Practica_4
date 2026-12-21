#ifndef HU07_GESTION_INVENTARIO_H
#define HU07_GESTION_INVENTARIO_H

#include "CatalogoEquipos.h"
#include "GestorIncidencias.h"

namespace hu07 {
Equipo* darAlta(CatalogoEquipos& catalogo, GestorIncidencias& gestorInc, const DatosEquipo& datos);
}  // namespace hu07
#endif
