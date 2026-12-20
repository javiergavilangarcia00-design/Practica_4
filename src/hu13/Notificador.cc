#include "Notificador.h"

void NotificadorSimulado::enviar(const CorreoElectronico& correo) {
    enviados_.push_back(correo);
    if (salida_ != nullptr) {
        *salida_ << "\n[EMAIL] Para: " << correo.destinatario
                 << "\n        Asunto: " << correo.asunto
                 << "\n        " << correo.cuerpo << '\n';
    }
}
