#ifndef CATALOGOEQUIPOS_H
#define CATALOGOEQUIPOS_H

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>
#include "Equipo.h"

class CatalogoEquipos {
public:
    // Se invoca tras cada cambio real de estado (HU-13 se conecta aqui).
    using AvisoCambioEstado = std::function<void(const Equipo& equipo, EstadoEquipo estadoAnterior)>;

private:
    std::vector<std::unique_ptr<Equipo>> equipos_;
    AvisoCambioEstado avisoCambioEstado_;

    int generarSiguienteId() const;

public:
    // Devuelve nullptr si el nombre esta vacio.
    Equipo* agregarEquipo(const DatosEquipo& datos,
                          EstadoEquipo estadoInicial = EstadoEquipo::Disponible);

    Equipo* buscarPorId(int idEquipo) const;

    std::vector<Equipo*> listarTodos() const;   // incluye equipos dados de baja
    std::vector<Equipo*> listarActivos() const; // excluye equipos dados de baja

    bool actualizarDatos(int idEquipo, const DatosEquipo& datos);
    bool cambiarEstado(int idEquipo, EstadoEquipo nuevoEstado);

    void setAvisoCambioEstado(AvisoCambioEstado aviso);

    std::size_t getTotalEquipos() const;
};

#endif
