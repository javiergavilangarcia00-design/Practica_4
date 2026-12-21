#ifndef HU11_INFORMES_FACTURACION_H
#define HU11_INFORMES_FACTURACION_H

#include <memory>
#include <string>
#include <vector>
#include "CatalogoEquipos.h"
#include "GestorReservasCompat.h"
#include "ModelosReserva.h"

namespace hu11 {
std::string generarCSV(const GestorReservas& gestorRes,
                       const CatalogoEquipos& catalogo,
                       const std::vector<std::unique_ptr<cict::Usuario>>& usuarios,
                       const std::string& fechaInicio,
                       const std::string& fechaFin,
                       const std::string& filtroEntidad,
                       float* totalOut = nullptr);
}  // namespace hu11
#endif
