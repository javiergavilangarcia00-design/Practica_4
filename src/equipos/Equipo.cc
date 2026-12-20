#include "Equipo.h"
#include <utility>

Equipo::Equipo(int idEquipo, DatosEquipo datos, EstadoEquipo estado)
    : idEquipo_(idEquipo), datos_(std::move(datos)), estado_(estado) {}

void Equipo::actualizar(const DatosEquipo& datos) { datos_ = datos; }
void Equipo::setEstado(EstadoEquipo nuevoEstado) { estado_ = nuevoEstado; }

int Equipo::getIdEquipo() const { return idEquipo_; }
const std::string& Equipo::getNombre() const { return datos_.nombre; }
const std::string& Equipo::getFoto() const { return datos_.foto; }
const std::string& Equipo::getCaracteristicas() const { return datos_.caracteristicas; }
const std::string& Equipo::getUbicacion() const { return datos_.ubicacion; }
bool Equipo::requiereSupervision() const { return datos_.requiereSupervision; }
EstadoEquipo Equipo::getEstado() const { return estado_; }

bool Equipo::estaDisponible() const {
    return estado_ == EstadoEquipo::Disponible;
}
