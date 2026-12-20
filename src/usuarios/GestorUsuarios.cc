#include "GestorUsuarios.h"

#include <algorithm>
#include <utility>

bool GestorUsuarios::agregarUsuario(std::unique_ptr<Usuario> usuario) {
    if (!usuario || usuario->getCorreoInstitucional().empty()) {
        return false;
    }
    if (buscarPorId(usuario->getIdUsuario()) != nullptr ||
        correoExiste(usuario->getCorreoInstitucional())) {
        return false;
    }
    usuarios_.push_back(std::move(usuario));
    return true;
}

Usuario* GestorUsuarios::buscarPorId(int idUsuario) const {
    for (const auto& usuario : usuarios_) {
        if (usuario->getIdUsuario() == idUsuario) {
            return usuario.get();
        }
    }
    return nullptr;
}

Usuario* GestorUsuarios::buscarPorCorreo(const std::string& correo) const {
    for (const auto& usuario : usuarios_) {
        if (usuario->getCorreoInstitucional() == correo) {
            return usuario.get();
        }
    }
    return nullptr;
}

bool GestorUsuarios::correoExiste(const std::string& correo) const {
    return buscarPorCorreo(correo) != nullptr;
}

std::vector<Usuario*> GestorUsuarios::listarPendientes() const {
    std::vector<Usuario*> pendientes;
    for (const auto& usuario : usuarios_) {
        if (usuario->getEstado() == EstadoCuenta::Pendiente) {
            pendientes.push_back(usuario.get());
        }
    }
    return pendientes;
}

std::vector<Usuario*> GestorUsuarios::listarTodos() const {
    std::vector<Usuario*> todos;
    todos.reserve(usuarios_.size());
    for (const auto& usuario : usuarios_) {
        todos.push_back(usuario.get());
    }
    return todos;
}

Usuario* GestorUsuarios::autenticar(const std::string& correo, const std::string& contrasena) const {
    Usuario* usuario = buscarPorCorreo(correo);
    if (usuario != nullptr && usuario->autenticar(correo, contrasena)) {
        return usuario;
    }
    return nullptr;
}

void GestorUsuarios::registrarMotivoRechazo(int idUsuario, const std::string& motivo) {
    motivosRechazo_[idUsuario] = motivo;
}

std::string GestorUsuarios::getMotivoRechazo(int idUsuario) const {
    auto it = motivosRechazo_.find(idUsuario);
    return (it != motivosRechazo_.end()) ? it->second : "";
}

std::size_t GestorUsuarios::getTotalUsuarios() const {
    return usuarios_.size();
}

int GestorUsuarios::generarSiguienteId() const {
    int maximo = 0;
    for (const auto& usuario : usuarios_) {
        maximo = std::max(maximo, usuario->getIdUsuario());
    }
    return maximo + 1;
}

void GestorUsuarios::setAvisoCuentaAprobada(AvisoCuentaAprobada aviso) {
    avisoCuentaAprobada_ = std::move(aviso);
}

void GestorUsuarios::avisarCuentaAprobada(const Usuario& usuario) const {
    if (avisoCuentaAprobada_) {
        avisoCuentaAprobada_(usuario);
    }
}
