#ifndef HU02_CONSULTA_CATALOGO_H
#define HU02_CONSULTA_CATALOGO_H

#include <string>
#include <vector>
#include "CatalogoEquipos.h"

namespace hu02 {
std::vector<Equipo*> filtrarEquipos(const CatalogoEquipos& catalogo, const std::string& filtro);
}  // namespace hu02
#endif
