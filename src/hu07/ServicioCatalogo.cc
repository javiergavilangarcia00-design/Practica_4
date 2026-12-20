#include "ServicioCatalogo.h"

#include "Texto.h"

namespace {

// Recorta los campos y comprueba los obligatorios (nombre y ubicacion).
bool normalizarDatos(const DatosEquipo& original, DatosEquipo& limpio) {
    limpio.nombre = texto::recortar(original.nombre);
    limpio.foto = texto::recortar(original.foto);
    limpio.caracteristicas = texto::recortar(original.caracteristicas);
    limpio.ubicacion = texto::recortar(original.ubicacion);
    limpio.requiereSupervision = original.requiereSupervision;
    return !limpio.nombre.empty() && !limpio.ubicacion.empty();
}

}  // namespace

ResultadoCatalogo ServicioCatalogo::altaEquipo(const Usuario& actor, const DatosEquipo& datos,
                                               int* idAsignado) {
    if (!actor.puedeGestionarEquipos()) {
        return ResultadoCatalogo::SinPermiso;
    }

    DatosEquipo limpios;
    if (!normalizarDatos(datos, limpios)) {
        return ResultadoCatalogo::DatosInvalidos;
    }

    const Equipo* nuevo = catalogo_.agregarEquipo(limpios);
    if (nuevo == nullptr) {
        return ResultadoCatalogo::DatosInvalidos;
    }
    if (idAsignado != nullptr) {
        *idAsignado = nuevo->getIdEquipo();
    }
    return ResultadoCatalogo::Exito;
}

ResultadoCatalogo ServicioCatalogo::modificarEquipo(const Usuario& actor, int idEquipo,
                                                    const DatosEquipo& datos) {
    if (!actor.puedeGestionarEquipos()) {
        return ResultadoCatalogo::SinPermiso;
    }

    const Equipo* equipo = catalogo_.buscarPorId(idEquipo);
    if (equipo == nullptr) {
        return ResultadoCatalogo::EquipoInexistente;
    }
    if (equipo->getEstado() == EstadoEquipo::Baja) {
        return ResultadoCatalogo::EquipoYaDadoDeBaja;
    }

    DatosEquipo limpios;
    if (!normalizarDatos(datos, limpios)) {
        return ResultadoCatalogo::DatosInvalidos;
    }
    catalogo_.actualizarDatos(idEquipo, limpios);
    return ResultadoCatalogo::Exito;
}

ResultadoCatalogo ServicioCatalogo::bajaEquipo(const Usuario& actor, int idEquipo) {
    if (!actor.puedeGestionarEquipos()) {
        return ResultadoCatalogo::SinPermiso;
    }

    const Equipo* equipo = catalogo_.buscarPorId(idEquipo);
    if (equipo == nullptr) {
        return ResultadoCatalogo::EquipoInexistente;
    }
    if (equipo->getEstado() == EstadoEquipo::Baja) {
        return ResultadoCatalogo::EquipoYaDadoDeBaja;
    }
    if (reservas_.tieneReservasActivas(idEquipo)) {
        return ResultadoCatalogo::TieneReservasActivas;
    }

    catalogo_.cambiarEstado(idEquipo, EstadoEquipo::Baja);
    return ResultadoCatalogo::Exito;
}
