#include <gtest/gtest.h>

#include "Administrador.h"
#include "CatalogoEquipos.h"
#include "DatosPrueba.h"
#include "Investigador.h"
#include "ServicioEstadoEquipos.h"
#include "Tecnico.h"

namespace {

class HU08Test : public ::testing::Test {
protected:
    CatalogoEquipos catalogo;
    ServicioEstadoEquipos servicio{catalogo};
    int idEquipo = 0;

    Tecnico tecnico{1, "Ana Torres", "11111111A", "tecnico@uco.es", "CICT", "t123"};
    Administrador admin{2, "Admin", "22222222B", "admin@uco.es", "CICT", "a123"};
    Investigador investigador{3, "Pablo Vega", "33333333C", "pablo@uco.es", "Fisica", "p123",
                              TipoInvestigador::UCO, "", EstadoCuenta::Aprobado};

    void SetUp() override {
        idEquipo = catalogo.agregarEquipo(datosEquipoSimple())->getIdEquipo();
    }

    EstadoEquipo estado() const { return catalogo.buscarPorId(idEquipo)->getEstado(); }
};

TEST_F(HU08Test, TecnicoPoneEquipoEnMantenimientoYLoVuelveADisponible) {
    EXPECT_EQ(servicio.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Mantenimiento), ResultadoEstado::Exito);
    EXPECT_EQ(estado(), EstadoEquipo::Mantenimiento);

    EXPECT_EQ(servicio.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Disponible), ResultadoEstado::Exito);
    EXPECT_EQ(estado(), EstadoEquipo::Disponible);
}

TEST_F(HU08Test, EnMantenimientoElEquipoNoEstaDisponibleParaNuevasReservas) {
    ASSERT_TRUE(catalogo.buscarPorId(idEquipo)->estaDisponible());

    ASSERT_EQ(servicio.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Mantenimiento), ResultadoEstado::Exito);
    EXPECT_FALSE(catalogo.buscarPorId(idEquipo)->estaDisponible());

    ASSERT_EQ(servicio.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Disponible), ResultadoEstado::Exito);
    EXPECT_TRUE(catalogo.buscarPorId(idEquipo)->estaDisponible());
}

TEST_F(HU08Test, SoloUnTecnicoActivoPuedeCambiarElEstado) {
    EXPECT_EQ(servicio.cambiarEstadoManual(admin, idEquipo, EstadoEquipo::Mantenimiento), ResultadoEstado::SinPermiso);
    EXPECT_EQ(servicio.cambiarEstadoManual(investigador, idEquipo, EstadoEquipo::Mantenimiento), ResultadoEstado::SinPermiso);

    Tecnico pendiente(9, "Pendiente", "99999999Z", "p@uco.es", "CICT", "x", EstadoCuenta::Pendiente);
    EXPECT_EQ(servicio.cambiarEstadoManual(pendiente, idEquipo, EstadoEquipo::Mantenimiento), ResultadoEstado::SinPermiso);
    EXPECT_EQ(estado(), EstadoEquipo::Disponible);
}

TEST_F(HU08Test, SoloSePermitenLosEstadosDisponibleYMantenimiento) {
    EXPECT_EQ(servicio.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Averiado), ResultadoEstado::EstadoNoPermitido);
    EXPECT_EQ(servicio.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Baja), ResultadoEstado::EstadoNoPermitido);
    EXPECT_EQ(estado(), EstadoEquipo::Disponible);
}

TEST_F(HU08Test, UnEquipoAveriadoNoSeDesbloqueaManualmente) {
    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Averiado);
    EXPECT_EQ(servicio.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Disponible), ResultadoEstado::EstadoNoPermitido);
    EXPECT_EQ(estado(), EstadoEquipo::Averiado);
}

TEST_F(HU08Test, EquipoInexistenteODadoDeBajaSeTrataComoInexistente) {
    EXPECT_EQ(servicio.cambiarEstadoManual(tecnico, 99, EstadoEquipo::Mantenimiento), ResultadoEstado::EquipoInexistente);

    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Baja);
    EXPECT_EQ(servicio.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Disponible), ResultadoEstado::EquipoInexistente);
    EXPECT_EQ(servicio.registrarRevision(tecnico, idEquipo, "2027-01-10", "ok"), ResultadoEstado::EquipoInexistente);
}

TEST_F(HU08Test, RegistrarRevisionGuardaElHistorialDelEquipo) {
    EXPECT_EQ(servicio.registrarRevision(tecnico, idEquipo, " 2027-01-10 ", " Calibrado "), ResultadoEstado::Exito);
    EXPECT_EQ(servicio.registrarRevision(tecnico, idEquipo, "2027-04-10", "Sin incidencias"), ResultadoEstado::Exito);

    const auto historial = servicio.historialRevisiones(idEquipo);
    ASSERT_EQ(historial.size(), std::size_t{2});
    EXPECT_EQ(historial[0].fecha, "2027-01-10");
    EXPECT_EQ(historial[0].observaciones, "Calibrado");
    EXPECT_EQ(historial[0].idTecnico, 1);
    EXPECT_EQ(historial[1].fecha, "2027-04-10");
    EXPECT_TRUE(servicio.historialRevisiones(99).empty());
}

TEST_F(HU08Test, RegistrarRevisionExigePermisoYFecha) {
    EXPECT_EQ(servicio.registrarRevision(investigador, idEquipo, "2027-01-10", "x"), ResultadoEstado::SinPermiso);
    EXPECT_EQ(servicio.registrarRevision(tecnico, idEquipo, "  ", "x"), ResultadoEstado::DatosInvalidos);
    EXPECT_TRUE(servicio.historialRevisiones(idEquipo).empty());
}

TEST_F(HU08Test, RegistrarRevisionNoCambiaElEstadoDelEquipo) {
    ASSERT_EQ(servicio.registrarRevision(tecnico, idEquipo, "2027-01-10", "ok"), ResultadoEstado::Exito);
    EXPECT_EQ(estado(), EstadoEquipo::Disponible);
}

}  // namespace
