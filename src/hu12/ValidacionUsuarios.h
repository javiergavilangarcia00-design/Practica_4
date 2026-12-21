#ifndef HU12_VALIDACION_USUARIOS_H
#define HU12_VALIDACION_USUARIOS_H

#include <memory>
#include <vector>
#include "ModelosReserva.h"

namespace hu12 {
bool resolverSolicitud(std::vector<std::unique_ptr<cict::Usuario>>& usuarios,
                       int idUsuario,
                       bool aprobar);
}  // namespace hu12
#endif
