#include "Usuario.h"
#include <utility>

Usuario::Usuario(int idUsuario,
                 std::string nombre,
                 std::string dniPasaporte,
                 std::string correoInstitucional,
                 std::string afiliacion,
                 std::string contrasena,
                 EstadoCuenta estado)
    : idUsuario_(idUsuario),
      nombre_(std::move(nombre)),
      dniPasaporte_(std::move(dniPasaporte)),
      correoInstitucional_(std::move(correoInstitucional)),
      afiliacion_(std::move(afiliacion)),
      contrasena_(std::move(contrasena)),
      estado_(estado) {}

int Usuario::getIdUsuario() const { return idUsuario_; }
const std::string& Usuario::getNombre() const { return nombre_; }
const std::string& Usuario::getDniPasaporte() const { return dniPasaporte_; }
const std::string& Usuario::getCorreoInstitucional() const { return correoInstitucional_; }
const std::string& Usuario::getAfiliacion() const { return afiliacion_; }
EstadoCuenta Usuario::getEstado() const { return estado_; }

void Usuario::setEstado(EstadoCuenta nuevoEstado) {
    estado_ = nuevoEstado;
}

void Usuario::registrarse() {
    // La validacion de correo y el alta se realizan en ServicioRegistro::registrarInvestigador (HU-01).
    estado_ = EstadoCuenta::Pendiente;
}

bool Usuario::puedeGestionarEquipos() const {
    return false;
}

bool Usuario::autenticar(const std::string& correo, const std::string& contrasena) const {
    if (correo.empty() || contrasena.empty()) {
        return false;
    }
    return correoInstitucional_ == correo &&
           contrasena_ == contrasena &&
           estado_ == EstadoCuenta::Aprobado;
}