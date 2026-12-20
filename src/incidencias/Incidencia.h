#ifndef INCIDENCIA_H
#define INCIDENCIA_H

#include <string>

class Incidencia {
private:
    int idIncidencia_;
    int idUsuario_;
    int idEquipo_;
    std::string fechaReporte_;  // Formato "AAAA-MM-DD"
    std::string descripcion_;
    std::string resolucion_;
    bool abierta_;

public:
    Incidencia(int idIncidencia,
               int idUsuario,
               int idEquipo,
               std::string fechaReporte,
               std::string descripcion,
               std::string resolucion = "",
               bool abierta = true);

    int getIdIncidencia() const;
    int getIdUsuario() const;
    int getIdEquipo() const;
    const std::string& getFechaReporte() const;
    const std::string& getDescripcion() const;
    const std::string& getResolucion() const;
    bool estaAbierta() const;

    // Preparado para la HU-10 (cierre de incidencias por el tecnico).
    bool cerrar(const std::string& resolucion);
};

#endif