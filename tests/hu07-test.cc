#include <cstddef>

#include <gtest/gtest.h>

#include "Administrador.h"
#include "CatalogoEquipos.h"
#include "DatosPrueba.h"
#include "GestorReservas.h"
#include "Investigador.h"
#include "ServicioCatalogo.h"
#include "Tecnico.h"

namespace {

class HU07Test : public ::testing::Test {
protected:
    CatalogoEquipos catalogo;
    GestorReservas reservas;
    ServicioCatalogo servicio{catalogo, reservas};

    Tecnico tecnico{1, "Ana Torres", "11111111A", "tecnico@uco.es", "CICT", "t123"};
    Administrador admin{2, "Admin", "22222222B", "admin@uco.es", "CICT", "a123"};
    Investigador investigador{3, "Pablo Vega", "33333333C", "pablo@uco.es", "Fisica", "p123",
                              TipoInvestigador::UCO, "", EstadoCuenta::Aprobado};
};

TEST_F(HU07Test, TecnicoDaDeAltaEquipoConTodosLosDatos) {
    int id = 0;
    EXPECT_EQ(servicio.altaEquipo(tecnico, datosEquipoComplejo(), &id), ResultadoCatalogo::Exito);
    EXPECT_EQ(id, 1);

    const Equipo* equipo = catalogo.buscarPorId(id);
    ASSERT_NE(equipo, nullptr);
    EXPECT_EQ(equipo->getNombre(), "Microscopio electronico");
    EXPECT_EQ(equipo->getFoto(), "microscopio.png");
    EXPECT_EQ(equipo->getCaracteristicas(), "Alta resolucion");
    EXPECT_EQ(equipo->getUbicacion(), "Laboratorio 2");
    EXPECT_TRUE(equipo->requiereSupervision());
    EXPECT_EQ(equipo->getEstado(), EstadoEquipo::Disponible);
}

TEST_F(HU07Test, EquipoSinMarcarNoRequiereSupervision) {
    int id = 0;
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple(), &id), ResultadoCatalogo::Exito);
    EXPECT_FALSE(catalogo.buscarPorId(id)->requiereSupervision());
}

TEST_F(HU07Test, AdministradorTambienPuedeGestionarElCatalogo) {
    EXPECT_EQ(servicio.altaEquipo(admin, datosEquipoSimple()), ResultadoCatalogo::Exito);
}

TEST_F(HU07Test, InvestigadorNoPuedeGestionarElCatalogo) {
    EXPECT_EQ(servicio.altaEquipo(investigador, datosEquipoSimple()), ResultadoCatalogo::SinPermiso);
    EXPECT_EQ(catalogo.getTotalEquipos(), std::size_t{0});
}

TEST_F(HU07Test, TecnicoPendienteNoPuedeGestionarElCatalogo) {
    Tecnico pendiente(9, "Pendiente", "99999999Z", "p@uco.es", "CICT", "x", EstadoCuenta::Pendiente);
    EXPECT_EQ(servicio.altaEquipo(pendiente, datosEquipoSimple()), ResultadoCatalogo::SinPermiso);
}

TEST_F(HU07Test, AltaExigeNombreYUbicacion) {
    DatosEquipo sinNombre = datosEquipoSimple("   ");
    EXPECT_EQ(servicio.altaEquipo(tecnico, sinNombre), ResultadoCatalogo::DatosInvalidos);

    DatosEquipo sinUbicacion = datosEquipoSimple();
    sinUbicacion.ubicacion = "";
    EXPECT_EQ(servicio.altaEquipo(tecnico, sinUbicacion), ResultadoCatalogo::DatosInvalidos);
    EXPECT_EQ(catalogo.getTotalEquipos(), std::size_t{0});
}

TEST_F(HU07Test, AltaRecortaEspaciosDeLosCampos) {
    int id = 0;
    DatosEquipo datos = datosEquipoSimple("  Autoclave  ");
    ASSERT_EQ(servicio.altaEquipo(tecnico, datos, &id), ResultadoCatalogo::Exito);
    EXPECT_EQ(catalogo.buscarPorId(id)->getNombre(), "Autoclave");
}

TEST_F(HU07Test, ModificarActualizaLosDatosYLaMarcaDeSupervision) {
    int id = 0;
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple(), &id), ResultadoCatalogo::Exito);

    DatosEquipo nuevos = datosEquipoComplejo("Centrifuga PRO");
    EXPECT_EQ(servicio.modificarEquipo(tecnico, id, nuevos), ResultadoCatalogo::Exito);

    const Equipo* equipo = catalogo.buscarPorId(id);
    EXPECT_EQ(equipo->getNombre(), "Centrifuga PRO");
    EXPECT_EQ(equipo->getUbicacion(), "Laboratorio 2");
    EXPECT_TRUE(equipo->requiereSupervision());
    EXPECT_EQ(equipo->getEstado(), EstadoEquipo::Disponible);
}

TEST_F(HU07Test, ModificarValidaPermisosExistenciaYDatos) {
    int id = 0;
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple(), &id), ResultadoCatalogo::Exito);

    EXPECT_EQ(servicio.modificarEquipo(investigador, id, datosEquipoSimple()), ResultadoCatalogo::SinPermiso);
    EXPECT_EQ(servicio.modificarEquipo(tecnico, 99, datosEquipoSimple()), ResultadoCatalogo::EquipoInexistente);
    EXPECT_EQ(servicio.modificarEquipo(tecnico, id, datosEquipoSimple("")), ResultadoCatalogo::DatosInvalidos);
    EXPECT_EQ(catalogo.buscarPorId(id)->getNombre(), "Centrifuga");
}

TEST_F(HU07Test, BajaOcultaElEquipoDelCatalogoActivo) {
    int id = 0;
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple(), &id), ResultadoCatalogo::Exito);

    EXPECT_EQ(servicio.bajaEquipo(tecnico, id), ResultadoCatalogo::Exito);
    EXPECT_EQ(catalogo.buscarPorId(id)->getEstado(), EstadoEquipo::Baja);
    EXPECT_TRUE(catalogo.listarActivos().empty());
    EXPECT_EQ(catalogo.getTotalEquipos(), std::size_t{1});
}

TEST_F(HU07Test, EquipoDadoDeBajaNoSePuedeModificarNiBajarDeNuevo) {
    int id = 0;
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple(), &id), ResultadoCatalogo::Exito);
    ASSERT_EQ(servicio.bajaEquipo(tecnico, id), ResultadoCatalogo::Exito);

    EXPECT_EQ(servicio.modificarEquipo(tecnico, id, datosEquipoSimple()), ResultadoCatalogo::EquipoYaDadoDeBaja);
    EXPECT_EQ(servicio.bajaEquipo(tecnico, id), ResultadoCatalogo::EquipoYaDadoDeBaja);
}

TEST_F(HU07Test, NoSePuedeDarDeBajaUnEquipoConReservasActivas) {
    int id = 0;
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple(), &id), ResultadoCatalogo::Exito);
    const int idReserva = reservas.registrarReserva(id, 3, "2027-01-10 10:00").getIdReserva();

    EXPECT_EQ(servicio.bajaEquipo(tecnico, id), ResultadoCatalogo::TieneReservasActivas);
    EXPECT_EQ(catalogo.buscarPorId(id)->getEstado(), EstadoEquipo::Disponible);

    ASSERT_TRUE(reservas.cancelar(idReserva));
    EXPECT_EQ(servicio.bajaEquipo(tecnico, id), ResultadoCatalogo::Exito);
}

TEST_F(HU07Test, BajaValidaPermisosYExistencia) {
    int id = 0;
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple(), &id), ResultadoCatalogo::Exito);

    EXPECT_EQ(servicio.bajaEquipo(investigador, id), ResultadoCatalogo::SinPermiso);
    EXPECT_EQ(servicio.bajaEquipo(tecnico, 99), ResultadoCatalogo::EquipoInexistente);
}

TEST_F(HU07Test, IdsDeEquipoSonCorrelativos) {
    int id1 = 0;
    int id2 = 0;
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple("A"), &id1), ResultadoCatalogo::Exito);
    ASSERT_EQ(servicio.altaEquipo(tecnico, datosEquipoSimple("B"), &id2), ResultadoCatalogo::Exito);
    EXPECT_EQ(id1, 1);
    EXPECT_EQ(id2, 2);
}

}  // namespace
