#include "Incidencia.h"
#include <cctype>
#include <utility>

namespace {

bool esTextoEnBlanco(const std::string& texto) {
    for (unsigned char c : texto) {
        if (!std::isspace(c)) {
            return false;
        }
    }
    return true;
}

}  // namespace

Incidencia::Incidencia(int idIncidencia,
                       int idUsuario,
                       int idEquipo,
                       std::string fechaReporte,
                       std::string descripcion,
                       std::string resolucion,
                       bool abierta)
    : idIncidencia_(idIncidencia),
      idUsuario_(idUsuario),
      idEquipo_(idEquipo),
      fechaReporte_(std::move(fechaReporte)),
      descripcion_(std::move(descripcion)),
      resolucion_(std::move(resolucion)),
      abierta_(abierta) {}

int Incidencia::getIdIncidencia() const { return idIncidencia_; }
int Incidencia::getIdUsuario() const { return idUsuario_; }
int Incidencia::getIdEquipo() const { return idEquipo_; }
const std::string& Incidencia::getFechaReporte() const { return fechaReporte_; }
const std::string& Incidencia::getDescripcion() const { return descripcion_; }
const std::string& Incidencia::getResolucion() const { return resolucion_; }
bool Incidencia::estaAbierta() const { return abierta_; }

bool Incidencia::cerrar(const std::string& resolucion) {
    if (!abierta_ || esTextoEnBlanco(resolucion)) {
        return false;
    }
    resolucion_ = resolucion;
    abierta_ = false;
    return true;
}