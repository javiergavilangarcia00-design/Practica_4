#ifndef SERVICIONOTIFICACIONES_H
#define SERVICIONOTIFICACIONES_H

#include "CatalogoEquipos.h"
#include "GestorReservas.h"
#include "GestorUsuarios.h"
#include "Notificador.h"

// HU-13: correos automaticos ante cambios criticos.
//  - Cuenta aprobada por el administrador (HU-12).
//  - Equipo reservado que pasa a Averiado o Mantenimiento: se cancelan sus
//    reservas activas y se avisa a cada investigador.
// Al construirse se engancha a GestorUsuarios y CatalogoEquipos, y se
// desengancha al destruirse.
class ServicioNotificaciones {
private:
    Notificador& notificador_;
    GestorUsuarios& usuarios_;
    GestorReservas& reservas_;
    CatalogoEquipos& catalogo_;

    void notificarCuentaAprobada(const Usuario& usuario);
    void gestionarCambioEstadoEquipo(const Equipo& equipo);

public:
    ServicioNotificaciones(Notificador& notificador, GestorUsuarios& usuarios,
                           GestorReservas& reservas, CatalogoEquipos& catalogo);
    ~ServicioNotificaciones();

    ServicioNotificaciones(const ServicioNotificaciones&) = delete;
    ServicioNotificaciones& operator=(const ServicioNotificaciones&) = delete;
};

#endif
