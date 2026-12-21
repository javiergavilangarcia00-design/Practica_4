#ifndef HU10_CIERRE_INCIDENCIAS_H
#define HU10_CIERRE_INCIDENCIAS_H

#include <string>
#include "CatalogoEquipos.h"
#include "GestorIncidencias.h"

namespace hu10 {
bool cerrar(CatalogoEquipos& catalogo, GestorIncidencias& gestorInc,
            int idIncidencia, const std::string& resolucion, bool bajaDefinitiva);
}  // namespace hu10
#endif
