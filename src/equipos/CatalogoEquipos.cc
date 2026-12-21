#include "CatalogoEquipos.h"

#include <algorithm>
#include <utility>

#include "Texto.h"

int CatalogoEquipos::generarSiguienteId() const {
    int maximo = 0;
    for (const auto& equipo : equipos_) {
        maximo = std::max(maximo, equipo->getIdEquipo());
    }
    return maximo + 1;
}

Equipo* CatalogoEquipos::agregarEquipo(const DatosEquipo& datos, EstadoEquipo estadoInicial) {
    if (texto::recortar(datos.nombre).empty()) {
        return nullptr;
    }
    equipos_.push_back(std::make_unique<Equipo>(generarSiguienteId(), datos, estadoInicial));
    return equipos_.back().get();
}

Equipo* CatalogoEquipos::buscarPorId(int idEquipo) const {
    for (const auto& equipo : equipos_) {
        if (equipo->getIdEquipo() == idEquipo) {
            return equipo.get();
        }
    }
    return nullptr;
}

std::vector<Equipo*> CatalogoEquipos::listarTodos() const {
    std::vector<Equipo*> todos;
    todos.reserve(equipos_.size());
    for (const auto& equipo : equipos_) {
        todos.push_back(equipo.get());
    }
    return todos;
}

std::vector<Equipo*> CatalogoEquipos::listarActivos() const {
    std::vector<Equipo*> activos;
    for (const auto& equipo : equipos_) {
        if (equipo->getEstado() != EstadoEquipo::BajaDefinitiva) {
            activos.push_back(equipo.get());
        }
    }
    return activos;
}

bool CatalogoEquipos::actualizarDatos(int idEquipo, const DatosEquipo& datos) {
    Equipo* equipo = buscarPorId(idEquipo);
    if (equipo == nullptr || texto::recortar(datos.nombre).empty()) {
        return false;
    }
    equipo->actualizar(datos);
    return true;
}

bool CatalogoEquipos::cambiarEstado(int idEquipo, EstadoEquipo nuevoEstado) {
    Equipo* equipo = buscarPorId(idEquipo);
    if (equipo == nullptr) {
        return false;
    }

    const EstadoEquipo anterior = equipo->getEstado();
    if (anterior == nuevoEstado) {
        return true;
    }

    equipo->setEstado(nuevoEstado);
    if (avisoCambioEstado_) {
        avisoCambioEstado_(*equipo, anterior);
    }
    return true;
}

void CatalogoEquipos::setAvisoCambioEstado(AvisoCambioEstado aviso) {
    avisoCambioEstado_ = std::move(aviso);
}

std::size_t CatalogoEquipos::getTotalEquipos() const {
    return equipos_.size();
}
