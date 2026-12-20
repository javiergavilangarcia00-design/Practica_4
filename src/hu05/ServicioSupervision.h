#ifndef SERVICIOSUPERVISION_H
#define SERVICIOSUPERVISION_H

#include <cstddef>
#include <string>
#include <vector>

#include "CatalogoEquipos.h"
#include "GestorReservas.h"
#include "GestorUsuarios.h"
#include "Investigador.h"

// Aviso que aparece en el panel del tecnico asignado.
struct AvisoSupervision {
    int idReserva;
    int idEquipo;
    int idInvestigador;
    int idTecnico;
};

enum class ResultadoSupervision {
    Exito,
    SinPermiso,
    ReservaInexistente,
    ReservaDeOtroUsuario,
    ReservaNoActiva,
    EquipoNoComplejo,
    YaSolicitada,
    SinTecnicosDisponibles
};

inline std::string resultadoSupervisionToString(ResultadoSupervision resultado) {
    switch (resultado) {
        case ResultadoSupervision::Exito:
            return "Supervision solicitada. El tecnico asignado ha sido notificado.";
        case ResultadoSupervision::SinPermiso:
            return "Tu cuenta no esta aprobada para solicitar supervision.";
        case ResultadoSupervision::ReservaInexistente:
            return "La reserva no existe.";
        case ResultadoSupervision::ReservaDeOtroUsuario:
            return "Solo puedes solicitar supervision para tus propias reservas.";
        case ResultadoSupervision::ReservaNoActiva:
            return "La reserva no esta activa.";
        case ResultadoSupervision::EquipoNoComplejo:
            return "La supervision tecnica solo esta disponible en equipos complejos.";
        case ResultadoSupervision::YaSolicitada:
            return "Esta reserva ya tiene supervision tecnica solicitada.";
        case ResultadoSupervision::SinTecnicosDisponibles:
            return "No hay tecnicos disponibles para asignar la supervision.";
    }
    return "Error desconocido.";
}

// HU-05: solicitud de supervision tecnica al reservar un equipo complejo.
class ServicioSupervision {
private:
    GestorReservas& reservas_;
    const CatalogoEquipos& catalogo_;
    const GestorUsuarios& usuarios_;
    std::vector<AvisoSupervision> avisos_;

    // ID del tecnico aprobado con menos avisos pendientes (0 si no hay ninguno).
    int elegirTecnico() const;

public:
    ServicioSupervision(GestorReservas& reservas,
                        const CatalogoEquipos& catalogo,
                        const GestorUsuarios& usuarios)
        : reservas_(reservas), catalogo_(catalogo), usuarios_(usuarios) {}

    // La opcion "solicitar tecnico" solo se habilita en equipos complejos.
    static bool puedeSolicitarTecnico(const Equipo& equipo);

    // Si hay exito y idTecnico no es nulo, recibe el tecnico asignado.
    ResultadoSupervision solicitarSupervision(const Investigador& solicitante,
                                              int idReserva,
                                              int* idTecnico = nullptr);

    // Panel del tecnico: avisos de reservas activas que le han sido asignadas.
    std::vector<AvisoSupervision> avisosDeTecnico(int idTecnico) const;
};

#endif
