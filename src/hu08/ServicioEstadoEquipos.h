#ifndef SERVICIOESTADOEQUIPOS_H
#define SERVICIOESTADOEQUIPOS_H

#include <string>
#include <vector>

#include "CatalogoEquipos.h"
#include "Usuario.h"

// Revision periodica registrada por un tecnico.
struct RegistroRevision {
    int idEquipo;
    int idTecnico;
    std::string fecha;
    std::string observaciones;
};

enum class ResultadoEstado {
    Exito,
    SinPermiso,
    EquipoInexistente,
    EstadoNoPermitido,
    DatosInvalidos
};

inline std::string resultadoEstadoToString(ResultadoEstado resultado) {
    switch (resultado) {
        case ResultadoEstado::Exito:
            return "Operacion realizada correctamente.";
        case ResultadoEstado::SinPermiso:
            return "Solo un tecnico de laboratorio con cuenta aprobada puede hacer esto.";
        case ResultadoEstado::EquipoInexistente:
            return "El equipo no existe en el catalogo.";
        case ResultadoEstado::EstadoNoPermitido:
            return "Cambio de estado no permitido (un equipo averiado se desbloquea cerrando su incidencia).";
        case ResultadoEstado::DatosInvalidos:
            return "Debes indicar la fecha de la revision.";
    }
    return "Error desconocido.";
}

// HU-08: revisiones periodicas y cambio manual Disponible <-> Mantenimiento.
class ServicioEstadoEquipos {
private:
    CatalogoEquipos& catalogo_;
    std::vector<RegistroRevision> revisiones_;

    Equipo* buscarEquipoActivo(int idEquipo) const;

public:
    explicit ServicioEstadoEquipos(CatalogoEquipos& catalogo) : catalogo_(catalogo) {}

    ResultadoEstado registrarRevision(const Usuario& actor, int idEquipo,
                                      const std::string& fecha,
                                      const std::string& observaciones);

    // En Mantenimiento el equipo no admite nuevas reservas hasta volver a Disponible.
    ResultadoEstado cambiarEstadoManual(const Usuario& actor, int idEquipo,
                                        EstadoEquipo nuevoEstado);

    std::vector<RegistroRevision> historialRevisiones(int idEquipo) const;
};

#endif
