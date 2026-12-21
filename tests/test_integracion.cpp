#include <cassert>
#include <memory>
#include <vector>

#include "ActualizacionEstado.h"
#include "AperturaIncidencias.h"
#include "CancelacionReservas.h"
#include "CatalogoEquipos.h"
#include "CierreIncidencias.h"
#include "ConsultaCatalogo.h"
#include "GestionInventario.h"
#include "GestionReservas.h"
#include "GestorIncidencias.h"
#include "GestorReservasCompat.h"
#include "InformesFacturacion.h"
#include "ModelosReserva.h"
#include "Notificaciones.h"
#include "RegistroUsuarios.h"
#include "SesionUsoReal.h"
#include "SupervisionTecnica.h"
#include "ValidacionUsuarios.h"

int main() {
    CatalogoEquipos catalogo;
    GestorIncidencias gestorInc;
    GestorReservas gestorRes;
    hu13::CentroNotificaciones notif;
    std::vector<std::unique_ptr<cict::Usuario>> usuarios;
    int nextUid = 1, nextRid = 1;

    int idUco = hu01::registrarUsuario(usuarios, nextUid, "Ana", "ana@uco.es", "Dpto. Informatica", true);
    int idExt = hu01::registrarUsuario(usuarios, nextUid, "Luis", "luis@empresa.com", "BioTech", false);
    assert(idUco > 0 && idExt > 0);
    assert(hu12::resolverSolicitud(usuarios, idUco, true));
    assert(hu12::resolverSolicitud(usuarios, idExt, true));

    Equipo* eq = hu07::darAlta(catalogo, gestorInc, {"Microscopio", "M-1", "Rabanales", 50.0f, true});
    assert(eq != nullptr && hu05::admiteSupervision(*eq));
    assert(hu02::filtrarEquipos(catalogo, "rabanales").size() == 1);

    auto rExt = hu03::reservarEquipo(usuarios[1].get(), usuarios, catalogo, gestorRes, nextRid, eq->getIdEquipo(), "2026-12-22", 10.0f, 12.0f, false);
    assert(rExt.idReserva > 0);

    auto rUco = hu03::reservarEquipo(usuarios[0].get(), usuarios, catalogo, gestorRes, nextRid, eq->getIdEquipo(), "2026-12-22", 10.0f, 12.0f, true);
    assert(rUco.idReserva > 0 && rUco.desplazadas.size() == 1);

    assert(hu09::confirmarUsoReal(gestorRes, rUco.idReserva, 10.0f, 12.0f));
    float total = 0.0f;
    std::string csv = hu11::generarCSV(gestorRes, catalogo, usuarios, "2026-12-01", "2026-12-31", "UCO", &total);
    assert(total == 100.0f && csv.find("Microscopio") != std::string::npos);

    std::size_t canc = 0;
    int idInc = hu06::reportar(idUco, eq->getIdEquipo(), "2026-12-21", 9, "Fallo", catalogo, gestorInc, gestorRes, &canc);
    assert(idInc > 0 && eq->getEstado() == EstadoEquipo::Averiado);
    assert(hu10::cerrar(catalogo, gestorInc, idInc, "Reparado", false));
    assert(eq->getEstado() == EstadoEquipo::Disponible);

    assert(hu08::cambiarEstado(catalogo, gestorInc, eq->getIdEquipo(), EstadoEquipo::Mantenimiento));
    assert(eq->getEstado() == EstadoEquipo::Mantenimiento);
    notif.enviar("Prueba OK");
    assert(notif.historial().size() == 1);

    return 0;
}
