#include "ServicioEstadoEquipos.h"

#include "Tecnico.h"
#include "Texto.h"

Equipo* ServicioEstadoEquipos::buscarEquipoActivo(int idEquipo) const {
    Equipo* equipo = catalogo_.buscarPorId(idEquipo);
    if (equipo == nullptr || equipo->getEstado() == EstadoEquipo::Baja) {
        return nullptr;
    }
    return equipo;
}

ResultadoEstado ServicioEstadoEquipos::registrarRevision(const Usuario& actor, int idEquipo,
                                                         const std::string& fecha,
                                                         const std::string& observaciones) {
    if (!esTecnicoActivo(actor)) {
        return ResultadoEstado::SinPermiso;
    }
    if (buscarEquipoActivo(idEquipo) == nullptr) {
        return ResultadoEstado::EquipoInexistente;
    }

    const std::string fechaLimpia = texto::recortar(fecha);
    if (fechaLimpia.empty()) {
        return ResultadoEstado::DatosInvalidos;
    }

    revisiones_.push_back({idEquipo, actor.getIdUsuario(), fechaLimpia,
                           texto::recortar(observaciones)});
    return ResultadoEstado::Exito;
}

ResultadoEstado ServicioEstadoEquipos::cambiarEstadoManual(const Usuario& actor, int idEquipo,
                                                           EstadoEquipo nuevoEstado) {
    if (!esTecnicoActivo(actor)) {
        return ResultadoEstado::SinPermiso;
    }

    const Equipo* equipo = buscarEquipoActivo(idEquipo);
    if (equipo == nullptr) {
        return ResultadoEstado::EquipoInexistente;
    }

    const bool destinoManual = nuevoEstado == EstadoEquipo::Disponible ||
                               nuevoEstado == EstadoEquipo::Mantenimiento;
    if (!destinoManual || equipo->getEstado() == EstadoEquipo::Averiado) {
        return ResultadoEstado::EstadoNoPermitido;
    }

    catalogo_.cambiarEstado(idEquipo, nuevoEstado);
    return ResultadoEstado::Exito;
}

std::vector<RegistroRevision> ServicioEstadoEquipos::historialRevisiones(int idEquipo) const {
    std::vector<RegistroRevision> resultado;
    for (const RegistroRevision& revision : revisiones_) {
        if (revision.idEquipo == idEquipo) {
            resultado.push_back(revision);
        }
    }
    return resultado;
}
