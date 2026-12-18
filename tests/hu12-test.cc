#include <cstddef>
#include <memory>
#include <string>

#include <gtest/gtest.h>

#include "Administrador.h"
#include "EstadoCuenta.h"
#include "GestorUsuarios.h"
#include "Investigador.h"

namespace {

class HU12_ValidacionUsuariosTest : public ::testing::Test {
protected:
    Administrador admin_{1, "Angel Ordonez", "12345678A", "admin@uco.es",
                         "CICT UCO", "admin123", EstadoCuenta::Aprobado};
    GestorUsuarios gestor_;

    void SetUp() override {
        gestor_.agregarUsuario(std::make_unique<Investigador>(
            2, "Laura Gomez", "23456789B", "laura.gomez@uco.es",
            "Dpto. Informatica", "1234", TipoInvestigador::UCO, "",
            EstadoCuenta::Pendiente));

        gestor_.agregarUsuario(std::make_unique<Investigador>(
            3, "Carlos Ruiz", "34567890C", "carlos.ruiz@biotech.es",
            "BioTech Sur", "1234", TipoInvestigador::Externo, "BioTech Sur",
            EstadoCuenta::Pendiente));

        gestor_.agregarUsuario(std::make_unique<Investigador>(
            4, "Marta Lopez", "45678901D", "marta.lopez@uco.es",
            "Dpto. Quimica", "1234", TipoInvestigador::UCO, "",
            EstadoCuenta::Aprobado));

        gestor_.agregarUsuario(std::make_unique<Investigador>(
            5, "Pedro Sanz", "56789012E", "pedro.sanz@uco.es",
            "Dpto. Fisica", "1234", TipoInvestigador::UCO, "",
            EstadoCuenta::Rechazado));
    }
};

// --- Bateria 1: Logica de Administrador (HU-12) ---

TEST_F(HU12_ValidacionUsuariosTest, ListarPendientesDevuelveSoloCuentasPendientes) {
    auto pendientes = admin_.listarPendientes(gestor_);
    ASSERT_EQ(pendientes.size(), std::size_t{2});
    EXPECT_EQ(pendientes[0]->getIdUsuario(), 2);
    EXPECT_EQ(pendientes[1]->getIdUsuario(), 3);
}

TEST_F(HU12_ValidacionUsuariosTest, AprobarComoUCOCambiaEstadoRolYPrioridad) {
    // ID 3 entra como Externo para comprobar que aprobar realmente reasigna el rol a UCO
    EXPECT_TRUE(admin_.aprobarUsuario(gestor_, 3, TipoInvestigador::UCO));

    auto* inv = dynamic_cast<Investigador*>(gestor_.buscarPorId(3));
    ASSERT_NE(inv, nullptr);
    EXPECT_EQ(inv->getEstado(), EstadoCuenta::Aprobado);
    EXPECT_EQ(inv->getTipo(), TipoInvestigador::UCO);
    EXPECT_EQ(inv->getRol(), "Investigador UCO");
    EXPECT_EQ(inv->obtenerPrioridad(), 2);
}

TEST_F(HU12_ValidacionUsuariosTest, AprobarComoExternoCambiaEstadoRolYPrioridad) {
    // ID 2 entra como UCO para comprobar que aprobar realmente reasigna el rol a Externo
    EXPECT_TRUE(admin_.aprobarUsuario(gestor_, 2, TipoInvestigador::Externo));

    auto* inv = dynamic_cast<Investigador*>(gestor_.buscarPorId(2));
    ASSERT_NE(inv, nullptr);
    EXPECT_EQ(inv->getEstado(), EstadoCuenta::Aprobado);
    EXPECT_EQ(inv->getTipo(), TipoInvestigador::Externo);
    EXPECT_EQ(inv->getRol(), "Investigador Externo");
    EXPECT_EQ(inv->obtenerPrioridad(), 1);
}

TEST_F(HU12_ValidacionUsuariosTest, RechazarPendienteConMotivoGuardaEstadoYMotivo) {
    EXPECT_TRUE(admin_.rechazarUsuario(gestor_, 3, "Afiliacion no verificada"));

    Usuario* usuario = gestor_.buscarPorId(3);
    ASSERT_NE(usuario, nullptr);
    EXPECT_EQ(usuario->getEstado(), EstadoCuenta::Rechazado);
    EXPECT_EQ(gestor_.getMotivoRechazo(3), "Afiliacion no verificada");
}

TEST_F(HU12_ValidacionUsuariosTest, ListarPendientesConGestorVacioDevuelveListaVacia) {
    GestorUsuarios gestorVacio;
    EXPECT_TRUE(admin_.listarPendientes(gestorVacio).empty());
}

TEST_F(HU12_ValidacionUsuariosTest, RechazarConMotivoVacioNoRegistraMotivo) {
    EXPECT_TRUE(admin_.rechazarUsuario(gestor_, 2, ""));

    Usuario* usuario = gestor_.buscarPorId(2);
    ASSERT_NE(usuario, nullptr);
    EXPECT_EQ(usuario->getEstado(), EstadoCuenta::Rechazado);
    EXPECT_EQ(gestor_.getMotivoRechazo(2), "");
}

TEST_F(HU12_ValidacionUsuariosTest, AprobarIdInexistenteDevuelveFalse) {
    EXPECT_FALSE(admin_.aprobarUsuario(gestor_, 999, TipoInvestigador::UCO));
}

TEST_F(HU12_ValidacionUsuariosTest, AprobarUsuarioYaProcesadoDevuelveFalse) {
    EXPECT_FALSE(admin_.aprobarUsuario(gestor_, 4, TipoInvestigador::UCO));  // Ya aprobado
    EXPECT_FALSE(admin_.aprobarUsuario(gestor_, 5, TipoInvestigador::UCO));  // Ya rechazado
}

TEST_F(HU12_ValidacionUsuariosTest, AprobarAdministradorPendienteDevuelveFalse) {
    gestor_.agregarUsuario(std::make_unique<Administrador>(
        6, "Admin Pendiente", "67890123F", "admin2@uco.es",
        "CICT UCO", "clave", EstadoCuenta::Pendiente));

    EXPECT_FALSE(admin_.aprobarUsuario(gestor_, 6, TipoInvestigador::UCO));
    Usuario* usuario = gestor_.buscarPorId(6);
    ASSERT_NE(usuario, nullptr);
    EXPECT_EQ(usuario->getEstado(), EstadoCuenta::Pendiente);
}

TEST_F(HU12_ValidacionUsuariosTest, RechazarInexistenteOYaProcesadoDevuelveFalse) {
    EXPECT_FALSE(admin_.rechazarUsuario(gestor_, 999, "No existe"));
    EXPECT_FALSE(admin_.rechazarUsuario(gestor_, 4, "Ya aprobado"));
    EXPECT_FALSE(admin_.rechazarUsuario(gestor_, 5, "Ya rechazado"));
}

TEST_F(HU12_ValidacionUsuariosTest, AdminNoAprobadoNoPuedeValidarUsuarios) {
    Administrador adminPendiente(10, "Otro Admin", "78901234G", "otro@uco.es",
                                 "CICT UCO", "clave", EstadoCuenta::Pendiente);

    EXPECT_TRUE(adminPendiente.listarPendientes(gestor_).empty());
    EXPECT_FALSE(adminPendiente.aprobarUsuario(gestor_, 2, TipoInvestigador::UCO));
    EXPECT_FALSE(adminPendiente.rechazarUsuario(gestor_, 3, "Sin permisos"));
}

// --- Bateria 2: GestorUsuarios y flujo de acceso ---

TEST(HU12_RegistroYAutenticacionTest, AgregarUsuarioValidoPermiteBuscarlo) {
    GestorUsuarios gestor;
    bool agregado = gestor.agregarUsuario(std::make_unique<Investigador>(
        1, "Elena Perez", "11111111A", "elena@uco.es",
        "Dpto. Biologia", "pass123", TipoInvestigador::UCO, "",
        EstadoCuenta::Pendiente));

    EXPECT_TRUE(agregado);
    EXPECT_EQ(gestor.getTotalUsuarios(), std::size_t{1});
    EXPECT_TRUE(gestor.correoExiste("elena@uco.es"));
    ASSERT_NE(gestor.buscarPorId(1), nullptr);
}

TEST(HU12_RegistroYAutenticacionTest, AgregarNuloOCorreoVacioDevuelveFalse) {
    GestorUsuarios gestor;
    EXPECT_FALSE(gestor.agregarUsuario(nullptr));
    EXPECT_FALSE(gestor.agregarUsuario(std::make_unique<Investigador>(
        1, "Sin Correo", "22222222B", "", "UCO", "pass123")));
    EXPECT_EQ(gestor.getTotalUsuarios(), std::size_t{0});
}

TEST(HU12_RegistroYAutenticacionTest, AgregarIdOCorreoDuplicadoDevuelveFalse) {
    GestorUsuarios gestor;
    ASSERT_TRUE(gestor.agregarUsuario(std::make_unique<Investigador>(
        1, "Usuario Uno", "11111111A", "uno@uco.es", "UCO", "1234")));

    // Mismo ID
    EXPECT_FALSE(gestor.agregarUsuario(std::make_unique<Investigador>(
        1, "Otro", "22222222B", "otro@uco.es", "UCO", "1234")));
    // Mismo correo
    EXPECT_FALSE(gestor.agregarUsuario(std::make_unique<Investigador>(
        2, "Duplicado", "33333333C", "uno@uco.es", "UCO", "1234")));
}

TEST(HU12_RegistroYAutenticacionTest, PendienteNoAccedeHastaSerAprobado) {
    GestorUsuarios gestor;
    Administrador admin(1, "Admin", "12345678A", "admin@uco.es", "CICT", "admin123");
    gestor.agregarUsuario(std::make_unique<Investigador>(
        2, "Laura", "23456789B", "laura@uco.es", "UCO", "1234",
        TipoInvestigador::UCO, "", EstadoCuenta::Pendiente));

    EXPECT_EQ(gestor.autenticar("laura@uco.es", "1234"), nullptr);

    ASSERT_TRUE(admin.aprobarUsuario(gestor, 2, TipoInvestigador::UCO));
    EXPECT_NE(gestor.autenticar("laura@uco.es", "1234"), nullptr);
}

TEST(HU12_RegistroYAutenticacionTest, RechazadoOCredencialesInvalidasNoAcceden) {
    GestorUsuarios gestor;
    Administrador admin(1, "Admin", "12345678A", "admin@uco.es", "CICT", "admin123");
    gestor.agregarUsuario(std::make_unique<Investigador>(
        2, "Marta", "45678901D", "marta@uco.es", "UCO", "1234",
        TipoInvestigador::UCO, "", EstadoCuenta::Pendiente));

    ASSERT_TRUE(admin.rechazarUsuario(gestor, 2, "Datos incorrectos"));
    EXPECT_EQ(gestor.autenticar("marta@uco.es", "1234"), nullptr);
    EXPECT_EQ(gestor.autenticar("marta@uco.es", "malaclave"), nullptr);
    EXPECT_EQ(gestor.autenticar("", "1234"), nullptr);
    EXPECT_EQ(gestor.autenticar("marta@uco.es", ""), nullptr);
}

}  // namespace