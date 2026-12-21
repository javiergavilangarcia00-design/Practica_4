#ifndef HU01_REGISTRO_USUARIOS_H
#define HU01_REGISTRO_USUARIOS_H

#include <memory>
#include <string>
#include <vector>
#include "ModelosReserva.h"

namespace hu01 {
bool correoValido(const std::string& correo);
int registrarUsuario(std::vector<std::unique_ptr<cict::Usuario>>& usuarios,
                     int& siguienteId,
                     const std::string& nombre,
                     const std::string& correo,
                     const std::string& afiliacion,
                     bool esUCO);
}  // namespace hu01
#endif
