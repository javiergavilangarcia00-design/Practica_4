#include <gtest/gtest.h>

#include "Administrador.h"
#include "CatalogoEquipos.h"
#include "DatosPrueba.h"
#include "GestorIncidencias.h"
#include "Investigador.h"
#include "ServicioIncidencias.h"
#include "Tecnico.h"

namespace {

class HU10Test : public ::testing::Test {
protected:
    CatalogoEquipos catalogo;
    GestorIncidencias incidencias;
    ServicioIncidencias servicio{incidencias, catalogo};
    int idEquipo = 0;

    Tecnico tecnico{1, "Ana Torres", "11111111A", "tecnico@uco.es", "CICT", "t123"};
    Administrador admin{2, "Admin", "22222222B", "admin@uco.es", "CICT", "a123"};
    Investigador investigador{3, "Pablo Vega", "33333333C", "pablo@uco.es", "Fisica", "p123",
                              TipoInvestigador::UCO, "", EstadoCuenta::Aprobado};

    void SetUp() override {
        idEquipo = catalogo.agregarEquipo(datosEquipoSimple())->getIdEquipo();
    }

    EstadoEquipo estado() const { return catalogo.buscarPorId(idEquipo)->getEstado(); }

    // Simula un parte abierto: la historia de abrir incidencias es de otro companero.
    int abrir(const std::string& descripcion = "No enciende") {
        catalogo.cambiarEstado(idEquipo, EstadoEquipo::Averiado);
        return incidencias.registrarIncidencia(idEquipo, 3, descripcion).getIdIncidencia();
    }
};

TEST_F(HU10Test, CerrarConComentarioGuardaLaResolucionYDesbloqueaElEquipo) {
    const int id = abrir();

    EXPECT_EQ(servicio.cerrarIncidencia(tecnico, id, " Cambiado el fusible "), ResultadoCierre::Exito);

    const Incidencia* incidencia = incidencias.buscarPorId(id);
    EXPECT_EQ(incidencia->getEstado(), EstadoIncidencia::Cerrada);
    EXPECT_EQ(incidencia->getComentarioResolucion(), "Cambiado el fusible");
    EXPECT_EQ(estado(), EstadoEquipo::Disponible);
    EXPECT_TRUE(incidencias.listarAbiertas().empty());
}

TEST_F(HU10Test, ElComentarioDeResolucionEsOpcional) {
    const int id = abrir();
    EXPECT_EQ(servicio.cerrarIncidencia(tecnico, id), ResultadoCierre::Exito);
    EXPECT_EQ(incidencias.buscarPorId(id)->getComentarioResolucion(), "");
    EXPECT_EQ(estado(), EstadoEquipo::Disponible);
}

TEST_F(HU10Test, TrasCerrarElParteElEquipoVuelveAEstarDisponibleParaReservas) {
    const int id = abrir();
    EXPECT_FALSE(catalogo.buscarPorId(idEquipo)->estaDisponible());

    ASSERT_EQ(servicio.cerrarIncidencia(tecnico, id, "Reparado"), ResultadoCierre::Exito);
    EXPECT_TRUE(catalogo.buscarPorId(idEquipo)->estaDisponible());
}

TEST_F(HU10Test, ConVariosPartesAbiertosElEquipoSigueAveriadoHastaCerrarElUltimo) {
    const int primero = abrir("Fallo de pantalla");
    const int segundo = abrir("Fallo de motor");

    ASSERT_EQ(servicio.cerrarIncidencia(tecnico, primero, "Pantalla cambiada"), ResultadoCierre::Exito);
    EXPECT_EQ(estado(), EstadoEquipo::Averiado);

    ASSERT_EQ(servicio.cerrarIncidencia(tecnico, segundo, "Motor cambiado"), ResultadoCierre::Exito);
    EXPECT_EQ(estado(), EstadoEquipo::Disponible);
}

TEST_F(HU10Test, SoloUnTecnicoActivoPuedeCerrarIncidencias) {
    const int id = abrir();

    EXPECT_EQ(servicio.cerrarIncidencia(investigador, id, "x"), ResultadoCierre::SinPermiso);
    EXPECT_EQ(servicio.cerrarIncidencia(admin, id, "x"), ResultadoCierre::SinPermiso);

    Tecnico pendiente(9, "Pendiente", "99999999Z", "p@uco.es", "CICT", "x", EstadoCuenta::Pendiente);
    EXPECT_EQ(servicio.cerrarIncidencia(pendiente, id, "x"), ResultadoCierre::SinPermiso);

    EXPECT_TRUE(incidencias.buscarPorId(id)->estaAbierta());
    EXPECT_EQ(estado(), EstadoEquipo::Averiado);
}

TEST_F(HU10Test, CerrarIncidenciaInexistenteOYaCerradaDevuelveError) {
    EXPECT_EQ(servicio.cerrarIncidencia(tecnico, 99, "x"), ResultadoCierre::IncidenciaInexistente);

    const int id = abrir();
    ASSERT_EQ(servicio.cerrarIncidencia(tecnico, id, "Reparado"), ResultadoCierre::Exito);
    EXPECT_EQ(servicio.cerrarIncidencia(tecnico, id, "Otra vez"), ResultadoCierre::YaCerrada);
    EXPECT_EQ(incidencias.buscarPorId(id)->getComentarioResolucion(), "Reparado");
}

TEST_F(HU10Test, CerrarElParteNoDesbloqueaUnEquipoEnMantenimientoNiDadoDeBaja) {
    const int id = abrir();

    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Baja);
    ASSERT_EQ(servicio.cerrarIncidencia(tecnico, id, "x"), ResultadoCierre::Exito);
    EXPECT_EQ(estado(), EstadoEquipo::Baja);
}

}  // namespace
