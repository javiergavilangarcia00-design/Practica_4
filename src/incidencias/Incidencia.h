#ifndef INCIDENCIA_H
#define INCIDENCIA_H

#include <string>
#include <utility>

class Incidencia {
private:
    int idIncidencia_;
    int idUsuario_;
    int idEquipo_;
    std::string fechaReporte_;
    std::string descripcion_;
    std::string resolucion_;
    bool abierta_;

public:
    Incidencia(int idIncidencia, int idUsuario, int idEquipo,
               std::string fechaReporte, std::string descripcion,
               std::string resolucion = "", bool abierta = true)
        : idIncidencia_(idIncidencia), idUsuario_(idUsuario), idEquipo_(idEquipo),
          fechaReporte_(std::move(fechaReporte)), descripcion_(std::move(descripcion)),
          resolucion_(std::move(resolucion)), abierta_(abierta) {}

    int getIdIncidencia() const { return idIncidencia_; }
    int getIdUsuario() const { return idUsuario_; }
    int getIdEquipo() const { return idEquipo_; }
    const std::string& getFechaReporte() const { return fechaReporte_; }
    const std::string& getDescripcion() const { return descripcion_; }
    const std::string& getResolucion() const { return resolucion_; }
    bool estaAbierta() const { return abierta_; }

    void cerrar(const std::string& resolucion) {
        resolucion_ = resolucion;
        abierta_ = false;
    }
};

#endif
