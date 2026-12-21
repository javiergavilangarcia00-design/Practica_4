#ifndef HU13_NOTIFICACIONES_H
#define HU13_NOTIFICACIONES_H

#include <string>
#include <vector>

namespace hu13 {
class CentroNotificaciones {
private:
    std::vector<std::string> historial_;

public:
    void enviar(const std::string& mensaje);
    const std::vector<std::string>& historial() const;
};
}  // namespace hu13
#endif
