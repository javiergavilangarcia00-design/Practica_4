#include "RegistroUsuarios.h"
#include "Texto.h"

namespace hu01 {
bool correoValido(const std::string& correo) {
    auto posAt = correo.find('@');
    if (posAt == std::string::npos || posAt == 0) return false;
    auto posDot = correo.find('.', posAt + 1);
    return posDot != std::string::npos && posDot + 1 < correo.size();
}

int registrarUsuario(std::vector<std::unique_ptr<cict::Usuario>>& usuarios,
                     int& siguienteId,
                     const std::string& nombre,
                     const std::string& correo,
                     const std::string& afiliacion,
                     bool esUCO) {
    std::string nom = texto::recortar(nombre);
    std::string mail = texto::recortar(correo);
    std::string afi = texto::recortar(afiliacion);
    if (nom.empty() || afi.empty() || !correoValido(mail)) return -1;
    for (const auto& u : usuarios) {
        if (!u->correo.empty() && texto::aMinusculas(u->correo) == texto::aMinusculas(mail)) {
            return -2;
        }
    }
    int id = siguienteId++;
    if (esUCO) {
        usuarios.push_back(std::make_unique<cict::InvestigadorUCO>(id, nom, afi, cict::EstadoCuenta::Pendiente, mail));
    } else {
        usuarios.push_back(std::make_unique<cict::InvestigadorExterno>(id, nom, afi, cict::EstadoCuenta::Pendiente, mail));
    }
    return id;
}
}  // namespace hu01
