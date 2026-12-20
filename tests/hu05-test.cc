#include <cstddef>
#include <memory>

#include <gtest/gtest.h>

#include "CatalogoEquipos.h"
#include "DatosPrueba.h"
#include "GestorReservas.h"
#include "GestorUsuarios.h"
#include "Investigador.h"
#include "ServicioSupervision.h"
#include "Tecnico.h"

namespace {

constexpr int kIdTecnico1 = 10;
constexpr int kIdTecnico2 = 11;
constexpr int kIdInvestigador = 3;
constexpr int kIdOtroInvestigador = 4;

class HU05Test : public ::testing::Test {
protected:
    GestorUsuarios usuarios;
    CatalogoEquipos catalogo;
    GestorReservas reservas;
    ServicioSupervision servicio{reservas, catalogo, usuarios};
    int idComplejo = 0;
    int idSimple = 0;

    Investigador investigador{kIdInvestigador, "Pablo Vega", "33333333C", "pablo@uco.es", "Fisica", "p123",
                              TipoInvestigador::UCO, "", EstadoCuenta::Aprobado};

    void SetUp() override {
        idComplejo = catalogo.agregarEquipo(datosEquipoComplejo())->getIdEquipo();
        idSimple = catalogo.agregarEquipo(datosEquipoSimple())->getIdEquipo();
        usuarios.agregarUsuario(std::make_unique<Tecnico>(
            kIdTecnico1, "Ana Torres", "11111111A", "ana@uco.es", "CICT", "t1"));
        usuarios.agregarUsuario(std::make_unique<Tecnico>(
            kIdTecnico2, "Luis Mora", "22222222B", "luis@uco.es", "CICT", "t2"));
    }

    int reservar(int idEquipo, const std::string& franja, int idInv = kIdInvestigador) {
        return reservas.registrarReserva(idEquipo, idInv, franja).getIdReserva();
    }
};

TEST_F(HU05Test, LaOpcionSoloSeHabilitaEnEquiposComplejos) {
    EXPECT_TRUE(ServicioSupervision::puedeSolicitarTecnico(*catalogo.buscarPorId(idComplejo)));
    EXPECT_FALSE(ServicioSupervision::puedeSolicitarTecnico(*catalogo.buscarPorId(idSimple)));
}

TEST_F(HU05Test, SolicitarSupervisionAsignaTecnicoYNotificaASuPanel) {
    const int idReserva = reservar(idComplejo, "2027-01-10 10:00");
    int tecnico = 0;

    EXPECT_EQ(servicio.solicitarSupervision(investigador, idReserva, &tecnico), ResultadoSupervision::Exito);
    EXPECT_TRUE(tecnico == kIdTecnico1 || tecnico == kIdTecnico2);

    const Reserva* reserva = reservas.buscarPorId(idReserva);
    EXPECT_TRUE(reserva->tieneSupervision());
    EXPECT_EQ(reserva->getIdTecnicoAsignado(), tecnico);

    const auto avisos = servicio.avisosDeTecnico(tecnico);
    ASSERT_EQ(avisos.size(), std::size_t{1});
    EXPECT_EQ(avisos[0].idReserva, idReserva);
    EXPECT_EQ(avisos[0].idEquipo, idComplejo);
    EXPECT_EQ(avisos[0].idInvestigador, kIdInvestigador);
}

TEST_F(HU05Test, ElOtroTecnicoNoRecibeElAviso) {
    const int idReserva = reservar(idComplejo, "2027-01-10 10:00");
    int tecnico = 0;
    ASSERT_EQ(servicio.solicitarSupervision(investigador, idReserva, &tecnico), ResultadoSupervision::Exito);

    const int otro = (tecnico == kIdTecnico1) ? kIdTecnico2 : kIdTecnico1;
    EXPECT_TRUE(servicio.avisosDeTecnico(otro).empty());
}

TEST_F(HU05Test, EquipoEstandarNoPermiteSolicitarTecnico) {
    const int idReserva = reservar(idSimple, "2027-01-10 10:00");

    EXPECT_EQ(servicio.solicitarSupervision(investigador, idReserva), ResultadoSupervision::EquipoNoComplejo);
    EXPECT_FALSE(reservas.buscarPorId(idReserva)->tieneSupervision());
    EXPECT_TRUE(servicio.avisosDeTecnico(kIdTecnico1).empty());
    EXPECT_TRUE(servicio.avisosDeTecnico(kIdTecnico2).empty());
}

TEST_F(HU05Test, NoSePuedeSolicitarDosVecesLaMismaSupervision) {
    const int idReserva = reservar(idComplejo, "2027-01-10 10:00");
    ASSERT_EQ(servicio.solicitarSupervision(investigador, idReserva), ResultadoSupervision::Exito);
    EXPECT_EQ(servicio.solicitarSupervision(investigador, idReserva), ResultadoSupervision::YaSolicitada);
}

TEST_F(HU05Test, ReparteLaCargaEntreLosTecnicos) {
    int primero = 0;
    int segundo = 0;
    ASSERT_EQ(servicio.solicitarSupervision(investigador, reservar(idComplejo, "2027-01-10 10:00"), &primero),
              ResultadoSupervision::Exito);
    ASSERT_EQ(servicio.solicitarSupervision(investigador, reservar(idComplejo, "2027-01-10 12:00"), &segundo),
              ResultadoSupervision::Exito);
    EXPECT_NE(primero, segundo);
}

TEST_F(HU05Test, ValidaReservaPropietarioYEstado) {
    EXPECT_EQ(servicio.solicitarSupervision(investigador, 99), ResultadoSupervision::ReservaInexistente);

    const int ajena = reservar(idComplejo, "2027-01-10 10:00", kIdOtroInvestigador);
    EXPECT_EQ(servicio.solicitarSupervision(investigador, ajena), ResultadoSupervision::ReservaDeOtroUsuario);

    const int cancelada = reservar(idComplejo, "2027-01-10 12:00");
    ASSERT_TRUE(reservas.cancelar(cancelada));
    EXPECT_EQ(servicio.solicitarSupervision(investigador, cancelada), ResultadoSupervision::ReservaNoActiva);
}

TEST_F(HU05Test, InvestigadorNoAprobadoNoPuedeSolicitarSupervision) {
    const int idReserva = reservar(idComplejo, "2027-01-10 10:00");
    Investigador pendiente(kIdInvestigador, "Pablo Vega", "33333333C", "pablo@uco.es", "Fisica", "p123",
                           TipoInvestigador::UCO, "", EstadoCuenta::Pendiente);
    EXPECT_EQ(servicio.solicitarSupervision(pendiente, idReserva), ResultadoSupervision::SinPermiso);
}

TEST_F(HU05Test, SinTecnicosAprobadosNoSeAsignaNada) {
    GestorUsuarios sinTecnicos;
    sinTecnicos.agregarUsuario(std::make_unique<Tecnico>(
        20, "Pendiente", "99999999Z", "p@uco.es", "CICT", "x", EstadoCuenta::Pendiente));
    ServicioSupervision otroServicio(reservas, catalogo, sinTecnicos);

    const int idReserva = reservar(idComplejo, "2027-01-10 10:00");
    EXPECT_EQ(otroServicio.solicitarSupervision(investigador, idReserva),
              ResultadoSupervision::SinTecnicosDisponibles);
    EXPECT_FALSE(reservas.buscarPorId(idReserva)->tieneSupervision());
}

TEST_F(HU05Test, ElAvisoDesapareceDelPanelSiSeCancelaLaReserva) {
    const int idReserva = reservar(idComplejo, "2027-01-10 10:00");
    int tecnico = 0;
    ASSERT_EQ(servicio.solicitarSupervision(investigador, idReserva, &tecnico), ResultadoSupervision::Exito);
    ASSERT_EQ(servicio.avisosDeTecnico(tecnico).size(), std::size_t{1});

    ASSERT_TRUE(reservas.cancelar(idReserva));
    EXPECT_TRUE(servicio.avisosDeTecnico(tecnico).empty());
}

}  // namespace
