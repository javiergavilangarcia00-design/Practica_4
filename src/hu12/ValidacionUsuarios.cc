#include "ValidacionUsuarios.h"

namespace hu12 {
bool resolverSolicitud(std::vector<std::unique_ptr<cict::Usuario>>& usuarios,
                       int idUsuario,
                       bool aprobar) {
    for (auto& u : usuarios) {
        if (u->id == idUsuario) {
            u->estadoCuenta = aprobar ? cict::EstadoCuenta::Aprobado : cict::EstadoCuenta::Denegado;
            return true;
        }
    }
    return false;
}
}  // namespace hu12
