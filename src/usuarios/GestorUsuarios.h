#ifndef GESTORUSUARIOS_H
#define GESTORUSUARIOS_H

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "Usuario.h"

class GestorUsuarios {
public:
    using AvisoCuentaAprobada = std::function<void(const Usuario&)>;

private:
    std::vector<std::unique_ptr<Usuario>> usuarios_;
    std::unordered_map<int, std::string> motivosRechazo_;
    AvisoCuentaAprobada avisoCuentaAprobada_;

public:
    bool agregarUsuario(std::unique_ptr<Usuario> usuario);

    Usuario* buscarPorId(int idUsuario) const;
    Usuario* buscarPorCorreo(const std::string& correo) const;
    bool correoExiste(const std::string& correo) const;

    std::vector<Usuario*> listarPendientes() const;
    std::vector<Usuario*> listarTodos() const;

    Usuario* autenticar(const std::string& correo, const std::string& contrasena) const;

    void registrarMotivoRechazo(int idUsuario, const std::string& motivo);
    std::string getMotivoRechazo(int idUsuario) const;

    std::size_t getTotalUsuarios() const;

    // HU-13: permite conectar un aviso que se dispara al aprobar una cuenta.
    void setAvisoCuentaAprobada(AvisoCuentaAprobada aviso);
    void avisarCuentaAprobada(const Usuario& usuario) const;

    // Siguiente ID libre (maximo existente + 1).
    int generarSiguienteId() const;
};

#endif