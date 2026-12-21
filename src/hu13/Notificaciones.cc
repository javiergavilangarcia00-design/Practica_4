#include "Notificaciones.h"

namespace hu13 {
void CentroNotificaciones::enviar(const std::string& mensaje) {
    historial_.push_back(mensaje);
}

const std::vector<std::string>& CentroNotificaciones::historial() const {
    return historial_;
}
}  // namespace hu13
