#include "GestionInventario.h"

namespace hu07 {
Equipo* darAlta(CatalogoEquipos& catalogo, GestorIncidencias& gestorInc, const DatosEquipo& datos) {
    Equipo* eq = catalogo.agregarEquipo(datos, EstadoEquipo::Disponible);
    if (eq != nullptr && !gestorInc.existeEquipo(eq->getIdEquipo())) {
        gestorInc.registrarEquipo(eq->getIdEquipo(), eq->getDatos().nombre, eq->getEstado());
    }
    return eq;
}
}  // namespace hu07
