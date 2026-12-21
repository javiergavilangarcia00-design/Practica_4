#ifndef GESTORINCIDENCIAS_H
#define GESTORINCIDENCIAS_H

#include <cstddef>
#include <map>
#include <string>
#include <vector>
#include "EstadoEquipo.h"
#include "Incidencia.h"

class GestorReservas;

struct InfoEquipo {
    int idEquipo;
    std::string nombre;
    EstadoEquipo estado;
};

class GestorIncidencias {
private:
    std::map<int, InfoEquipo> equipos_;
    std::vector<Incidencia> incidencias_;
    int siguienteIdIncidencia_ = 1;

public:
    bool registrarEquipo(int idEquipo,
                         const std::string& nombre,
                         EstadoEquipo estado = EstadoEquipo::Disponible);
    bool existeEquipo(int idEquipo) const;
    bool getEstadoEquipo(int idEquipo, EstadoEquipo& salida) const;
    bool setEstadoEquipo(int idEquipo, EstadoEquipo nuevoEstado);

    bool equipoReservable(int idEquipo) const;
    bool puedeReservarEnFranja(const GestorReservas& gestorReservas,
                               int idEquipo,
                               const std::string& fecha,
                               int horaInicio,
                               int horaFin) const;

    int abrirIncidencia(int idUsuario,
                        int idEquipo,
                        const std::string& fechaReporte,
                        const std::string& descripcion,
                        GestorReservas* gestorReservas = nullptr,
                        int horaReporte = 0,
                        std::size_t* reservasCanceladas = nullptr);

    bool cerrarIncidencia(int idIncidencia,
                          const std::string& resolucion,
                          bool bajaDefinitiva = false);

    const Incidencia* buscarPorId(int idIncidencia) const;
    bool tieneIncidenciaAbierta(int idEquipo) const;

    std::vector<InfoEquipo> listarEquipos() const;
    std::vector<Incidencia> listarTodas() const;
    std::vector<Incidencia> listarAbiertas() const;
    std::vector<Incidencia> listarPorEquipo(int idEquipo) const;
    std::size_t getTotalIncidencias() const;
};

#endif
