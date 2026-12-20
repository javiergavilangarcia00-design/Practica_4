#include "Administrador.h"
#include <utility>

Administrador::Administrador(int idUsuario,
                             std::string nombre,
                             std::string dniPasaporte,
                             std::string correoInstitucional,
                             std::string afiliacion,
                             std::string contrasena,
                             EstadoCuenta estado)
    : Usuario(idUsuario,
              std::move(nombre),
              std::move(dniPasaporte),
              std::move(correoInstitucional),
              std::move(afiliacion),
              std::move(contrasena),
              estado) {}

std::string Administrador::getRol() const {
    return "Administrador";
}

bool Administrador::puedeGestionarEquipos() const {
    return getEstado() == EstadoCuenta::Aprobado;
}

std::vector<Usuario*> Administrador::listarPendientes(const GestorUsuarios& gestor) const {
    if (getEstado() != EstadoCuenta::Aprobado) {
        return {};
    }
    return gestor.listarPendientes();
}

bool Administrador::aprobarUsuario(GestorUsuarios& gestor,
                                   int idUsuario,
                                   TipoInvestigador tipoAsignado) const {
    if (getEstado() != EstadoCuenta::Aprobado) {
        return false;
    }

    Usuario* usuario = gestor.buscarPorId(idUsuario);
    if (usuario == nullptr || usuario->getEstado() != EstadoCuenta::Pendiente) {
        return false;
    }

    auto* investigador = dynamic_cast<Investigador*>(usuario);
    if (investigador == nullptr) {
        return false;
    }

    investigador->setTipo(tipoAsignado);
    investigador->setEstado(EstadoCuenta::Aprobado);
    gestor.avisarCuentaAprobada(*investigador);  // HU-13: email de cuenta aprobada
    return true;
}

bool Administrador::rechazarUsuario(GestorUsuarios& gestor,
                                    int idUsuario,
                                    const std::string& motivo) const {
    if (getEstado() != EstadoCuenta::Aprobado) {
        return false;
    }

    Usuario* usuario = gestor.buscarPorId(idUsuario);
    if (usuario == nullptr || usuario->getEstado() != EstadoCuenta::Pendiente) {
        return false;
    }

    usuario->setEstado(EstadoCuenta::Rechazado);
    if (!motivo.empty()) {
        gestor.registrarMotivoRechazo(idUsuario, motivo);
    }
    // En HU-13 Jesús podrá conectar aquí el aviso de rechazo con motivo.
    return true;
}