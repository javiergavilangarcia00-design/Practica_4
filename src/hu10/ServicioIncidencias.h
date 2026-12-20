#ifndef SERVICIOINCIDENCIAS_H
#define SERVICIOINCIDENCIAS_H

#include <string>

#include "CatalogoEquipos.h"
#include "GestorIncidencias.h"
#include "Usuario.h"

enum class ResultadoCierre {
    Exito,
    SinPermiso,
    IncidenciaInexistente,
    YaCerrada
};

inline std::string resultadoCierreToString(ResultadoCierre resultado) {
    switch (resultado) {
        case ResultadoCierre::Exito:
            return "Incidencia cerrada.";
        case ResultadoCierre::SinPermiso:
            return "Solo un tecnico de laboratorio con cuenta aprobada puede cerrar incidencias.";
        case ResultadoCierre::IncidenciaInexistente:
            return "La incidencia no existe.";
        case ResultadoCierre::YaCerrada:
            return "La incidencia ya estaba cerrada.";
    }
    return "Error desconocido.";
}

// HU-10: cierre de partes de incidencia y desbloqueo del equipo.
class ServicioIncidencias {
private:
    GestorIncidencias& incidencias_;
    CatalogoEquipos& catalogo_;

public:
    ServicioIncidencias(GestorIncidencias& incidencias, CatalogoEquipos& catalogo)
        : incidencias_(incidencias), catalogo_(catalogo) {}

    // Cierra el parte con un comentario de resolucion (opcional). Si era el
    // ultimo parte abierto del equipo averiado, este pasa a Disponible.
    ResultadoCierre cerrarIncidencia(const Usuario& actor, int idIncidencia,
                                     const std::string& comentarioResolucion = "");
};

#endif
