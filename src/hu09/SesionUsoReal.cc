#include "SesionUsoReal.h"

namespace hu09 {
bool confirmarUsoReal(GestorReservas& gestorRes, int idReserva, float inicioReal, float finReal) {
    return gestorRes.registrarUsoReal(idReserva, inicioReal, finReal);
}
}  // namespace hu09
