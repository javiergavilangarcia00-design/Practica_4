#include "ServicioSupervision.h"

#include <limits>

#include "Tecnico.h"

bool ServicioSupervision::puedeSolicitarTecnico(const Equipo& equipo) {
    return equipo.requiereSupervision();
}

int ServicioSupervision::elegirTecnico() const {
    int elegido = 0;
    std::size_t cargaMinima = std::numeric_limits<std::size_t>::max();

    for (const Usuario* usuario : usuarios_.listarTodos()) {
        if (!esTecnicoActivo(*usuario)) {
            continue;
        }
        const std::size_t carga = avisosDeTecnico(usuario->getIdUsuario()).size();
        if (carga < cargaMinima) {
            cargaMinima = carga;
            elegido = usuario->getIdUsuario();
        }
    }
    return elegido;
}

ResultadoSupervision ServicioSupervision::solicitarSupervision(const Investigador& solicitante,
                                                               int idReserva,
                                                               int* idTecnico) {
    if (solicitante.getEstado() != EstadoCuenta::Aprobado) {
        return ResultadoSupervision::SinPermiso;
    }

    Reserva* reserva = reservas_.buscarPorId(idReserva);
    if (reserva == nullptr) {
        return ResultadoSupervision::ReservaInexistente;
    }
    if (reserva->getIdInvestigador() != solicitante.getIdUsuario()) {
        return ResultadoSupervision::ReservaDeOtroUsuario;
    }
    if (!reserva->estaActiva()) {
        return ResultadoSupervision::ReservaNoActiva;
    }

    const Equipo* equipo = catalogo_.buscarPorId(reserva->getIdEquipo());
    if (equipo == nullptr || !puedeSolicitarTecnico(*equipo)) {
        return ResultadoSupervision::EquipoNoComplejo;
    }
    if (reserva->tieneSupervision()) {
        return ResultadoSupervision::YaSolicitada;
    }

    const int tecnico = elegirTecnico();
    if (tecnico == 0) {
        return ResultadoSupervision::SinTecnicosDisponibles;
    }

    reserva->asignarTecnico(tecnico);
    avisos_.push_back({reserva->getIdReserva(), reserva->getIdEquipo(),
                       reserva->getIdInvestigador(), tecnico});
    if (idTecnico != nullptr) {
        *idTecnico = tecnico;
    }
    return ResultadoSupervision::Exito;
}

std::vector<AvisoSupervision> ServicioSupervision::avisosDeTecnico(int idTecnico) const {
    std::vector<AvisoSupervision> resultado;
    for (const AvisoSupervision& aviso : avisos_) {
        if (aviso.idTecnico != idTecnico) {
            continue;
        }
        const Reserva* reserva = reservas_.buscarPorId(aviso.idReserva);
        if (reserva != nullptr && reserva->estaActiva()) {
            resultado.push_back(aviso);
        }
    }
    return resultado;
}
