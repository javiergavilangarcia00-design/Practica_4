#ifndef SERVICIOCATALOGO_H
#define SERVICIOCATALOGO_H

#include <string>

#include "CatalogoEquipos.h"
#include "GestorReservas.h"
#include "Usuario.h"

enum class ResultadoCatalogo {
    Exito,
    SinPermiso,
    DatosInvalidos,
    EquipoInexistente,
    EquipoYaDadoDeBaja,
    TieneReservasActivas
};

inline std::string resultadoCatalogoToString(ResultadoCatalogo resultado) {
    switch (resultado) {
        case ResultadoCatalogo::Exito:
            return "Operacion realizada correctamente.";
        case ResultadoCatalogo::SinPermiso:
            return "Solo un tecnico de laboratorio o un administrador pueden gestionar el catalogo.";
        case ResultadoCatalogo::DatosInvalidos:
            return "El nombre y la ubicacion del equipo son obligatorios.";
        case ResultadoCatalogo::EquipoInexistente:
            return "El equipo no existe en el catalogo.";
        case ResultadoCatalogo::EquipoYaDadoDeBaja:
            return "El equipo ya esta dado de baja.";
        case ResultadoCatalogo::TieneReservasActivas:
            return "No se puede dar de baja: el equipo tiene reservas activas.";
    }
    return "Error desconocido.";
}

// HU-07: alta, baja y modificacion de equipos del catalogo.
class ServicioCatalogo {
private:
    CatalogoEquipos& catalogo_;
    const GestorReservas& reservas_;

public:
    ServicioCatalogo(CatalogoEquipos& catalogo, const GestorReservas& reservas)
        : catalogo_(catalogo), reservas_(reservas) {}

    // Si hay exito y idAsignado no es nulo, recibe el ID del nuevo equipo.
    ResultadoCatalogo altaEquipo(const Usuario& actor, const DatosEquipo& datos,
                                 int* idAsignado = nullptr);
    ResultadoCatalogo modificarEquipo(const Usuario& actor, int idEquipo, const DatosEquipo& datos);
    // Baja logica: el equipo deja de listarse y de ser reservable.
    ResultadoCatalogo bajaEquipo(const Usuario& actor, int idEquipo);
};

#endif
