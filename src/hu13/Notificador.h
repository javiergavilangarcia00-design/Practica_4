#ifndef NOTIFICADOR_H
#define NOTIFICADOR_H

#include <ostream>
#include <string>
#include <vector>

struct CorreoElectronico {
    std::string destinatario;
    std::string asunto;
    std::string cuerpo;
};

// Canal de envio de correos. Permite sustituir la simulacion por un SMTP real.
class Notificador {
public:
    virtual ~Notificador() = default;
    virtual void enviar(const CorreoElectronico& correo) = 0;
};

// Simula el envio: guarda los correos y, opcionalmente, los muestra por una salida.
class NotificadorSimulado : public Notificador {
private:
    std::vector<CorreoElectronico> enviados_;
    std::ostream* salida_;

public:
    explicit NotificadorSimulado(std::ostream* salida = nullptr) : salida_(salida) {}

    void enviar(const CorreoElectronico& correo) override;
    const std::vector<CorreoElectronico>& getEnviados() const { return enviados_; }
};

#endif
