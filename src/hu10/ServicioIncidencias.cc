#include "ServicioIncidencias.h"

#include "Tecnico.h"
#include "Texto.h"

ResultadoCierre ServicioIncidencias::cerrarIncidencia(const Usuario& actor, int idIncidencia,
                                                      const std::string& comentarioResolucion) {
    if (!esTecnicoActivo(actor)) {
        return ResultadoCierre::SinPermiso;
    }

    Incidencia* incidencia = incidencias_.buscarPorId(idIncidencia);
    if (incidencia == nullptr) {
        return ResultadoCierre::IncidenciaInexistente;
    }
    if (!incidencia->cerrar(texto::recortar(comentarioResolucion))) {
        return ResultadoCierre::YaCerrada;
    }

    const int idEquipo = incidencia->getIdEquipo();
    const Equipo* equipo = catalogo_.buscarPorId(idEquipo);
    const bool quedanPartesAbiertos = incidencias_.hayAbiertasDeEquipo(idEquipo);
    if (equipo != nullptr && equipo->getEstado() == EstadoEquipo::Averiado && !quedanPartesAbiertos) {
        catalogo_.cambiarEstado(idEquipo, EstadoEquipo::Disponible);
    }
    return ResultadoCierre::Exito;
}
