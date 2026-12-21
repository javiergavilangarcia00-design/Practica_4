#ifndef CATALOGOEQUIPOS_H
#define CATALOGOEQUIPOS_H

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>
#include "Equipo.h"

class CatalogoEquipos {
public:
    using AvisoCambioEstado = std::function<void(const Equipo&, EstadoEquipo anterior)>;

private:
    std::vector<std::unique_ptr<Equipo>> equipos_;
    AvisoCambioEstado avisoCambioEstado_;

    int generarSiguienteId() const;

public:
    Equipo* agregarEquipo(const DatosEquipo& datos, EstadoEquipo estadoInicial = EstadoEquipo::Disponible);
    Equipo* buscarPorId(int idEquipo) const;
    std::vector<Equipo*> listarTodos() const;
    std::vector<Equipo*> listarActivos() const;
    bool actualizarDatos(int idEquipo, const DatosEquipo& datos);
    bool cambiarEstado(int idEquipo, EstadoEquipo nuevoEstado);
    void setAvisoCambioEstado(AvisoCambioEstado aviso);
    std::size_t getTotalEquipos() const;
};

#endif
