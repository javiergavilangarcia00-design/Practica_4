#ifndef HU04_CANCELACION_RESERVAS_H
#define HU04_CANCELACION_RESERVAS_H

#include "GestorReservasCompat.h"

namespace hu04 {
bool cancelar(GestorReservas& gestorRes, int idReserva, int idUsuario);
}  // namespace hu04
#endif
