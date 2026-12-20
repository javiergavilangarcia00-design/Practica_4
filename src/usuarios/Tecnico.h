#ifndef TECNICO_H
#define TECNICO_H

#include <string>
#include <utility>
#include "Usuario.h"

class Tecnico : public Usuario {
public:
    Tecnico(int idUsuario,
            std::string nombre,
            std::string dniPasaporte,
            std::string correoInstitucional,
            std::string afiliacion,
            std::string contrasena,
            EstadoCuenta estado = EstadoCuenta::Aprobado)
        : Usuario(idUsuario, std::move(nombre), std::move(dniPasaporte),
                  std::move(correoInstitucional), std::move(afiliacion),
                  std::move(contrasena), estado) {}

    std::string getRol() const override { return "Tecnico de laboratorio"; }

    bool puedeGestionarEquipos() const override {
        return getEstado() == EstadoCuenta::Aprobado;
    }
};

// True si el usuario es un tecnico de laboratorio con la cuenta aprobada.
inline bool esTecnicoActivo(const Usuario& usuario) {
    return dynamic_cast<const Tecnico*>(&usuario) != nullptr &&
           usuario.getEstado() == EstadoCuenta::Aprobado;
}

#endif
