#include "GestionReservas.h"

namespace hu03 {
ResultadoReserva reservarEquipo(const cict::Usuario* usuario,
                                const std::vector<std::unique_ptr<cict::Usuario>>& usuarios,
                                const CatalogoEquipos& catalogo,
                                GestorReservas& gestorRes,
                                int& siguienteIdReserva,
                                int idEquipo,
                                const std::string& fecha,
                                float horaInicio,
                                float horaFin,
                                bool solicitaTecnico) {
    ResultadoReserva res;
    if (usuario == nullptr || usuario->estadoCuenta != cict::EstadoCuenta::Aprobado) {
        res.mensaje = "Tu cuenta debe estar aprobada para poder reservar.";
        return res;
    }
    Equipo* eq = catalogo.buscarPorId(idEquipo);
    if (eq == nullptr || !eq->estaDisponible()) {
        res.mensaje = "El equipo no existe o no está disponible.";
        return res;
    }
    if (!cict::Reserva::esFechaValida(fecha) || horaFin <= horaInicio || horaFin > 24.0f) {
        res.mensaje = "Fecha u horario no válidos.";
        return res;
    }
    if (solicitaTecnico && !eq->getDatos().requiereSupervision) {
        solicitaTecnico = false;
    }

    for (const auto& r : gestorRes.listarTodas()) {
        if (r.solapa(idEquipo, fecha, horaInicio, horaFin)) {
            int prioActual = 0;
            for (const auto& u : usuarios) {
                if (u->id == r.idUsuario) {
                    prioActual = u->prioridad();
                    break;
                }
            }
            if (usuario->prioridad() > prioActual) {
                res.desplazadas.push_back(r.id);
            } else {
                res.mensaje = "Franja ocupada por una reserva de igual o mayor prioridad.";
                return res;
            }
        }
    }

    for (int idDesp : res.desplazadas) {
        gestorRes.cancelarReserva(idDesp, 0, fecha, static_cast<int>(horaInicio), 0);
    }

    res.idReserva = siguienteIdReserva++;
    gestorRes.agregarReserva(cict::Reserva(res.idReserva, usuario->id, idEquipo, fecha, horaInicio, horaFin, true, cict::SesionUso(), solicitaTecnico));
    res.mensaje = "Reserva confirmada correctamente.";
    return res;
}
}  // namespace hu03
