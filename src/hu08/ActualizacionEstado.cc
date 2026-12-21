#include "ActualizacionEstado.h"

namespace hu08 {
bool cambiarEstado(CatalogoEquipos& catalogo, GestorIncidencias& gestorInc, int idEquipo, EstadoEquipo nuevoEstado) {
    if (!catalogo.cambiarEstado(idEquipo, nuevoEstado)) return false;
    Equipo* eq = catalogo.buscarPorId(idEquipo);
    if (eq != nullptr) {
        if (!gestorInc.existeEquipo(idEquipo)) {
            gestorInc.registrarEquipo(idEquipo, eq->getDatos().nombre, nuevoEstado);
        } else {
            gestorInc.setEstadoEquipo(idEquipo, nuevoEstado);
        }
    }
    return true;
}
}  // namespace hu08
