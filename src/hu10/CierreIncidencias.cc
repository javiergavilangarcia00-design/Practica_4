#include "CierreIncidencias.h"

namespace hu10 {
bool cerrar(CatalogoEquipos& catalogo, GestorIncidencias& gestorInc,
            int idIncidencia, const std::string& resolucion, bool bajaDefinitiva) {
    const Incidencia* inc = gestorInc.buscarPorId(idIncidencia);
    if (inc == nullptr) return false;
    int idEq = inc->getIdEquipo();
    if (!gestorInc.cerrarIncidencia(idIncidencia, resolucion, bajaDefinitiva)) return false;
    catalogo.cambiarEstado(idEq, bajaDefinitiva ? EstadoEquipo::BajaDefinitiva : EstadoEquipo::Disponible);
    return true;
}
}  // namespace hu10
