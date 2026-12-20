#ifndef ADMINISTRADOR_H
#define ADMINISTRADOR_H

#include <string>
#include <vector>
#include "Usuario.h"
#include "Investigador.h"
#include "GestorUsuarios.h"

class Administrador : public Usuario {
public:
    Administrador(int idUsuario,
                  std::string nombre,
                  std::string dniPasaporte,
                  std::string correoInstitucional,
                  std::string afiliacion,
                  std::string contrasena,
                  EstadoCuenta estado = EstadoCuenta::Aprobado);

    std::string getRol() const override;
    bool puedeGestionarEquipos() const override;

    std::vector<Usuario*> listarPendientes(const GestorUsuarios& gestor) const;
    bool aprobarUsuario(GestorUsuarios& gestor, int idUsuario, TipoInvestigador tipoAsignado) const;
    bool rechazarUsuario(GestorUsuarios& gestor, int idUsuario, const std::string& motivo = "") const;
};

#endif