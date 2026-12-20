#ifndef USUARIO_H
#define USUARIO_H

#include <string>
#include "EstadoCuenta.h"

class Usuario {
private:
    int idUsuario_;
    std::string nombre_;
    std::string dniPasaporte_;
    std::string correoInstitucional_;
    std::string afiliacion_;
    std::string contrasena_;
    EstadoCuenta estado_;

public:
    Usuario(int idUsuario,
            std::string nombre,
            std::string dniPasaporte,
            std::string correoInstitucional,
            std::string afiliacion,
            std::string contrasena,
            EstadoCuenta estado = EstadoCuenta::Pendiente);

    virtual ~Usuario() = default;

    int getIdUsuario() const;
    const std::string& getNombre() const;
    const std::string& getDniPasaporte() const;
    const std::string& getCorreoInstitucional() const;
    const std::string& getAfiliacion() const;
    EstadoCuenta getEstado() const;

    void setEstado(EstadoCuenta nuevoEstado);

    virtual void registrarse();
    bool autenticar(const std::string& correo, const std::string& contrasena) const;
    virtual std::string getRol() const = 0;

    // Permiso para gestionar el catalogo de equipos (tecnico o administrador aprobados).
    virtual bool puedeGestionarEquipos() const;
};

#endif