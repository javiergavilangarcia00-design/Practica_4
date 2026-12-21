#include "CancelacionReservas.h"

namespace hu04 {
bool cancelar(GestorReservas& gestorRes, int idReserva, int idUsuario) {
    return gestorRes.cancelarReserva(idReserva, idUsuario, "2026-12-21", 0, 0);
}
}  // namespace hu04
