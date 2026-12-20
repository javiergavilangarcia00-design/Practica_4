#include <cstddef>
#include <memory>
#include <string>

#include <gtest/gtest.h>

#include "Administrador.h"
#include "CatalogoEquipos.h"
#include "DatosPrueba.h"
#include "GestorReservas.h"
#include "GestorUsuarios.h"
#include "Investigador.h"
#include "Notificador.h"
#include "ServicioEstadoEquipos.h"
#include "ServicioNotificaciones.h"
#include "Tecnico.h"

namespace {

bool contiene(const std::string& texto, const std::string& fragmento) {
    return texto.find(fragmento) != std::string::npos;
}

class HU13Test : public ::testing::Test {
protected:
    GestorUsuarios usuarios;
    CatalogoEquipos catalogo;
    GestorReservas reservas;
    NotificadorSimulado notificador;
    ServicioNotificaciones notificaciones{notificador, usuarios, reservas, catalogo};
    int idEquipo = 0;

    Administrador admin{1, "Admin", "11111111A", "admin@uco.es", "CICT", "a123"};
    Tecnico tecnico{5, "Ana Torres", "55555555E", "tecnico@uco.es", "CICT", "t123"};

    void SetUp() override {
        usuarios.agregarUsuario(std::make_unique<Investigador>(
            2, "Laura Gomez", "22222222B", "laura@uco.es", "Informatica", "l123",
            TipoInvestigador::UCO, "", EstadoCuenta::Pendiente));
        usuarios.agregarUsuario(std::make_unique<Investigador>(
            3, "Pablo Vega", "33333333C", "pablo@uco.es", "Fisica", "p123",
            TipoInvestigador::UCO, "", EstadoCuenta::Aprobado));
        usuarios.agregarUsuario(std::make_unique<Investigador>(
            4, "Marta Lopez", "44444444D", "marta@uco.es", "Quimica", "m123",
            TipoInvestigador::UCO, "", EstadoCuenta::Aprobado));
        idEquipo = catalogo.agregarEquipo(datosEquipoSimple())->getIdEquipo();
    }

    std::size_t totalCorreos() const { return notificador.getEnviados().size(); }
    const CorreoElectronico& ultimoCorreo() const { return notificador.getEnviados().back(); }
};

TEST_F(HU13Test, AprobarUnaCuentaEnviaEmailAlUsuario) {
    ASSERT_TRUE(admin.aprobarUsuario(usuarios, 2, TipoInvestigador::UCO));

    ASSERT_EQ(totalCorreos(), std::size_t{1});
    EXPECT_EQ(ultimoCorreo().destinatario, "laura@uco.es");
    EXPECT_EQ(ultimoCorreo().asunto, "Cuenta aprobada");
    EXPECT_TRUE(contiene(ultimoCorreo().cuerpo, "Laura Gomez"));
}

TEST_F(HU13Test, RechazarOAprobarSinExitoNoEnviaEmail) {
    EXPECT_FALSE(admin.aprobarUsuario(usuarios, 99, TipoInvestigador::UCO));
    EXPECT_FALSE(admin.aprobarUsuario(usuarios, 3, TipoInvestigador::UCO));  // ya aprobado
    ASSERT_TRUE(admin.rechazarUsuario(usuarios, 2, "Datos incorrectos"));
    EXPECT_EQ(totalCorreos(), std::size_t{0});
}

TEST_F(HU13Test, EquipoReservadoQuePasaAAveriadoCancelaLaReservaYAvisa) {
    int idReserva = 0;
    idReserva = reservas.registrarReserva(idEquipo, 3, "2027-01-10 10:00").getIdReserva();

    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Averiado);

    EXPECT_FALSE(reservas.buscarPorId(idReserva)->estaActiva());
    ASSERT_EQ(totalCorreos(), std::size_t{1});
    EXPECT_EQ(ultimoCorreo().destinatario, "pablo@uco.es");
    EXPECT_EQ(ultimoCorreo().asunto, "Reserva cancelada");
    EXPECT_TRUE(contiene(ultimoCorreo().cuerpo, "Averiado"));
    EXPECT_TRUE(contiene(ultimoCorreo().cuerpo, "Centrifuga"));
}

TEST_F(HU13Test, EquipoReservadoQuePasaAMantenimientoCancelaLaReservaYAvisa) {
    int idReserva = 0;
    idReserva = reservas.registrarReserva(idEquipo, 3, "2027-01-10 10:00").getIdReserva();

    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Mantenimiento);

    EXPECT_FALSE(reservas.buscarPorId(idReserva)->estaActiva());
    ASSERT_EQ(totalCorreos(), std::size_t{1});
    EXPECT_TRUE(contiene(ultimoCorreo().cuerpo, "Mantenimiento"));
}

TEST_F(HU13Test, SeAvisaATodosLosInvestigadoresConReservaActiva) {
    reservas.registrarReserva(idEquipo, 3, "2027-01-10 10:00");
    reservas.registrarReserva(idEquipo, 4, "2027-01-10 12:00");

    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Averiado);

    ASSERT_EQ(totalCorreos(), std::size_t{2});
    EXPECT_EQ(notificador.getEnviados()[0].destinatario, "pablo@uco.es");
    EXPECT_EQ(notificador.getEnviados()[1].destinatario, "marta@uco.es");
}

TEST_F(HU13Test, NoSeAvisaPorReservasYaCanceladasNiDeOtrosEquipos) {
    const int otro = catalogo.agregarEquipo(datosEquipoSimple("Autoclave"))->getIdEquipo();
    int cancelada = 0;
    int deOtroEquipo = 0;
    cancelada = reservas.registrarReserva(idEquipo, 3, "2027-01-10 10:00").getIdReserva();
    deOtroEquipo = reservas.registrarReserva(otro, 4, "2027-01-10 10:00").getIdReserva();
    ASSERT_TRUE(reservas.cancelar(cancelada));

    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Averiado);

    EXPECT_EQ(totalCorreos(), std::size_t{0});
    EXPECT_TRUE(reservas.buscarPorId(deOtroEquipo)->estaActiva());
}

TEST_F(HU13Test, EquipoSinReservasNoGeneraCorreos) {
    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Averiado);
    EXPECT_EQ(totalCorreos(), std::size_t{0});
}

TEST_F(HU13Test, VolverADisponibleOBajaNoCancelaNiAvisa) {
    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Mantenimiento);
    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Disponible);
    reservas.registrarReserva(idEquipo, 3, "2027-01-10 10:00");

    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Baja);

    EXPECT_EQ(totalCorreos(), std::size_t{0});
    EXPECT_EQ(reservas.listarActivasDeEquipo(idEquipo).size(), std::size_t{1});
}

TEST_F(HU13Test, PonerEnMantenimientoDesdeHU08DisparaLaCancelacion) {
    ServicioEstadoEquipos estados(catalogo);
    reservas.registrarReserva(idEquipo, 3, "2027-01-10 10:00");

    ASSERT_EQ(estados.cambiarEstadoManual(tecnico, idEquipo, EstadoEquipo::Mantenimiento), ResultadoEstado::Exito);

    ASSERT_EQ(totalCorreos(), std::size_t{1});
    EXPECT_EQ(ultimoCorreo().destinatario, "pablo@uco.es");
}

TEST(HU13DesconexionTest, TrasDestruirElServicioYaNoSeEnvianCorreos) {
    GestorUsuarios usuarios;
    CatalogoEquipos catalogo;
    GestorReservas reservas;
    NotificadorSimulado notificador;
    usuarios.agregarUsuario(std::make_unique<Investigador>(
        3, "Pablo Vega", "33333333C", "pablo@uco.es", "Fisica", "p123",
        TipoInvestigador::UCO, "", EstadoCuenta::Aprobado));
    const int idEquipo = catalogo.agregarEquipo(datosEquipoSimple())->getIdEquipo();
    reservas.registrarReserva(idEquipo, 3, "2027-01-10 10:00");

    {
        ServicioNotificaciones servicio(notificador, usuarios, reservas, catalogo);
    }
    catalogo.cambiarEstado(idEquipo, EstadoEquipo::Averiado);

    EXPECT_TRUE(notificador.getEnviados().empty());
}

}  // namespace
