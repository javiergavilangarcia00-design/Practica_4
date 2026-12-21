#include "AperturaIncidencias.h"

namespace hu06 {
int reportar(int idUsuario, int idEquipo, const std::string& fecha, int hora,
             const std::string& descripcion, CatalogoEquipos& catalogo,
             GestorIncidencias& gestorInc, GestorReservas& gestorRes,
             std::size_t* canceladas) {
    Equipo* eq = catalogo.buscarPorId(idEquipo);
    if (eq == nullptr) return -1;
    if (!gestorInc.existeEquipo(idEquipo)) {
        gestorInc.registrarEquipo(idEquipo, eq->getDatos().nombre, eq->getEstado());
    }
    int id = gestorInc.abrirIncidencia(idUsuario, idEquipo, fecha, descripcion, &gestorRes, hora, canceladas);
    if (id > 0) {
        catalogo.cambiarEstado(idEquipo, EstadoEquipo::Averiado);
    }
    return id;
}
}  // namespace hu06
