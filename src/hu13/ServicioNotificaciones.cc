#include "ServicioNotificaciones.h"

#include <string>

ServicioNotificaciones::ServicioNotificaciones(Notificador& notificador, GestorUsuarios& usuarios,
                                               GestorReservas& reservas, CatalogoEquipos& catalogo)
    : notificador_(notificador), usuarios_(usuarios), reservas_(reservas), catalogo_(catalogo) {
    usuarios_.setAvisoCuentaAprobada(
        [this](const Usuario& usuario) { notificarCuentaAprobada(usuario); });
    catalogo_.setAvisoCambioEstado(
        [this](const Equipo& equipo, EstadoEquipo) { gestionarCambioEstadoEquipo(equipo); });
}

ServicioNotificaciones::~ServicioNotificaciones() {
    usuarios_.setAvisoCuentaAprobada(nullptr);
    catalogo_.setAvisoCambioEstado(nullptr);
}

void ServicioNotificaciones::notificarCuentaAprobada(const Usuario& usuario) {
    notificador_.enviar({
        usuario.getCorreoInstitucional(),
        "Cuenta aprobada",
        "Hola " + usuario.getNombre() +
            ", tu cuenta ha sido aprobada. Ya puedes acceder a la plataforma de reservas."});
}

void ServicioNotificaciones::gestionarCambioEstadoEquipo(const Equipo& equipo) {
    const EstadoEquipo estado = equipo.getEstado();
    if (estado != EstadoEquipo::Averiado && estado != EstadoEquipo::Mantenimiento) {
        return;
    }

    for (const Reserva* reserva : reservas_.cancelarReservasDeEquipo(equipo.getIdEquipo())) {
        const Usuario* investigador = usuarios_.buscarPorId(reserva->getIdInvestigador());
        if (investigador == nullptr) {
            continue;
        }
        notificador_.enviar({
            investigador->getCorreoInstitucional(),
            "Reserva cancelada",
            "Hola " + investigador->getNombre() + ", tu reserva #" +
                std::to_string(reserva->getIdReserva()) + " del equipo '" + equipo.getNombre() +
                "' (" + reserva->getFranja() + ") ha sido cancelada porque el equipo ha pasado a estado " +
                estadoEquipoToString(estado) + "."});
    }
}
