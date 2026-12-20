#include <cstddef>
#include <memory>
#include <string>

#include <gtest/gtest.h>

#include "Administrador.h"
#include "EstadoCuenta.h"
#include "GestorUsuarios.h"
#include "Investigador.h"
#include "ServicioRegistro.h"
#include "ValidadorCorreo.h"

namespace {

SolicitudRegistro solicitudValida() {
    SolicitudRegistro solicitud;
    solicitud.nombre = "Elena Perez";
    solicitud.dniPasaporte = "11111111A";
    solicitud.correo = "elena.perez@uco.es";
    solicitud.afiliacion = "Dpto. Biologia";
    solicitud.contrasena = "pass123";
    return solicitud;
}

// --- Bateria 1: validacion del formato de correo ---

TEST(HU01_ValidadorCorreoTest, AceptaCorreosConFormatoValido) {
    EXPECT_TRUE(ValidadorCorreo::tieneFormatoValido("laura.gomez@uco.es"));
    EXPECT_TRUE(ValidadorCorreo::tieneFormatoValido("a_b+c-d@sub.empresa.com"));
    EXPECT_TRUE(ValidadorCorreo::tieneFormatoValido("x@biotech-sur.es"));
}

TEST(HU01_ValidadorCorreoTest, RechazaCorreosConFormatoInvalido) {
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido(""));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("sinarroba.uco.es"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("@uco.es"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("laura@"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("laura@uco"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("laura@@uco.es"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("la ura@uco.es"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("laura..gomez@uco.es"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido(".laura@uco.es"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("laura@uco..es"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("laura@-uco.es"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("laura@uco.e"));
    EXPECT_FALSE(ValidadorCorreo::tieneFormatoValido("laura@uco.e5"));
}

TEST(HU01_ValidadorCorreoTest, DetectaDominiosPersonales) {
    EXPECT_TRUE(ValidadorCorreo::esDominioPersonal("alguien@gmail.com"));
    EXPECT_TRUE(ValidadorCorreo::esDominioPersonal("alguien@HOTMAIL.com"));
    EXPECT_FALSE(ValidadorCorreo::esDominioPersonal("alguien@uco.es"));
    EXPECT_FALSE(ValidadorCorreo::esDominioPersonal("alguien@biotech.es"));
    EXPECT_FALSE(ValidadorCorreo::esInstitucionalOCorporativo("alguien@gmail.com"));
    EXPECT_TRUE(ValidadorCorreo::esInstitucionalOCorporativo("alguien@uco.es"));
}

TEST(HU01_ValidadorCorreoTest, NormalizarRecortaYPasaAMinusculas) {
    EXPECT_EQ(ValidadorCorreo::normalizar("  Laura.Gomez@UCO.es \t"), "laura.gomez@uco.es");
    EXPECT_EQ(ValidadorCorreo::normalizar("   "), "");
}

// --- Bateria 2: registro de investigadores ---

TEST(HU01_RegistroTest, RegistroValidoDejaCuentaPendienteSinAcceso) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    int id = -1;

    EXPECT_EQ(registro.registrarInvestigador(solicitudValida(), &id), ResultadoRegistro::Exito);
    EXPECT_EQ(id, 1);
    EXPECT_EQ(gestor.getTotalUsuarios(), std::size_t{1});

    Usuario* usuario = gestor.buscarPorId(id);
    ASSERT_NE(usuario, nullptr);
    EXPECT_EQ(usuario->getEstado(), EstadoCuenta::Pendiente);
    EXPECT_NE(dynamic_cast<Investigador*>(usuario), nullptr);
    EXPECT_EQ(gestor.autenticar("elena.perez@uco.es", "pass123"), nullptr);
}

TEST(HU01_RegistroTest, TrasRegistroApareceEnListaDePendientes) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    Administrador admin(1, "Admin", "12345678A", "admin@uco.es", "CICT", "admin123");
    ASSERT_TRUE(gestor.agregarUsuario(std::make_unique<Administrador>(
        100, "Otro", "00000000Z", "otro@uco.es", "CICT", "x", EstadoCuenta::Aprobado)));
    ASSERT_EQ(registro.registrarInvestigador(solicitudValida()), ResultadoRegistro::Exito);

    auto pendientes = admin.listarPendientes(gestor);
    ASSERT_EQ(pendientes.size(), std::size_t{1});
    EXPECT_EQ(pendientes[0]->getCorreoInstitucional(), "elena.perez@uco.es");
}

TEST(HU01_RegistroTest, TrasAprobarElAdminLaCuentaYaPuedeAcceder) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    Administrador admin(1, "Admin", "12345678A", "admin@uco.es", "CICT", "admin123");
    int id = -1;
    ASSERT_EQ(registro.registrarInvestigador(solicitudValida(), &id), ResultadoRegistro::Exito);

    ASSERT_TRUE(admin.aprobarUsuario(gestor, id, TipoInvestigador::UCO));
    EXPECT_NE(gestor.autenticar("elena.perez@uco.es", "pass123"), nullptr);
}

TEST(HU01_RegistroTest, CorreoSeGuardaNormalizadoYDatosRecortados) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    SolicitudRegistro solicitud = solicitudValida();
    solicitud.correo = "  Elena.Perez@UCO.es ";
    solicitud.nombre = "  Elena Perez  ";

    int id = -1;
    ASSERT_EQ(registro.registrarInvestigador(solicitud, &id), ResultadoRegistro::Exito);

    Usuario* usuario = gestor.buscarPorId(id);
    ASSERT_NE(usuario, nullptr);
    EXPECT_EQ(usuario->getCorreoInstitucional(), "elena.perez@uco.es");
    EXPECT_EQ(usuario->getNombre(), "Elena Perez");
}

TEST(HU01_RegistroTest, ConEmpresaSeRegistraComoExternoProvisional) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    SolicitudRegistro solicitud = solicitudValida();
    solicitud.correo = "carlos.ruiz@biotech.es";
    solicitud.empresa = "BioTech Sur";

    int id = -1;
    ASSERT_EQ(registro.registrarInvestigador(solicitud, &id), ResultadoRegistro::Exito);

    auto* inv = dynamic_cast<Investigador*>(gestor.buscarPorId(id));
    ASSERT_NE(inv, nullptr);
    EXPECT_EQ(inv->getTipo(), TipoInvestigador::Externo);
    EXPECT_EQ(inv->getEmpresa(), "BioTech Sur");
    EXPECT_EQ(inv->getEstado(), EstadoCuenta::Pendiente);
}

TEST(HU01_RegistroTest, CorreoConFormatoInvalidoEsRechazado) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    SolicitudRegistro solicitud = solicitudValida();
    solicitud.correo = "elena.perez.uco.es";

    EXPECT_EQ(registro.registrarInvestigador(solicitud), ResultadoRegistro::CorreoInvalido);
    EXPECT_EQ(gestor.getTotalUsuarios(), std::size_t{0});
}

TEST(HU01_RegistroTest, CorreoPersonalEsRechazado) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    SolicitudRegistro solicitud = solicitudValida();
    solicitud.correo = "elena@gmail.com";

    EXPECT_EQ(registro.registrarInvestigador(solicitud), ResultadoRegistro::CorreoNoInstitucional);
    EXPECT_EQ(gestor.getTotalUsuarios(), std::size_t{0});
}

TEST(HU01_RegistroTest, CorreoDuplicadoEsRechazadoSinDistinguirMayusculas) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    ASSERT_EQ(registro.registrarInvestigador(solicitudValida()), ResultadoRegistro::Exito);

    SolicitudRegistro duplicada = solicitudValida();
    duplicada.correo = "ELENA.PEREZ@uco.es";
    EXPECT_EQ(registro.registrarInvestigador(duplicada), ResultadoRegistro::CorreoDuplicado);
    EXPECT_EQ(gestor.getTotalUsuarios(), std::size_t{1});
}

TEST(HU01_RegistroTest, CamposObligatoriosVaciosSonRechazados) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);

    SolicitudRegistro sinNombre = solicitudValida();
    sinNombre.nombre = "   ";
    EXPECT_EQ(registro.registrarInvestigador(sinNombre), ResultadoRegistro::DatosIncompletos);

    SolicitudRegistro sinDni = solicitudValida();
    sinDni.dniPasaporte.clear();
    EXPECT_EQ(registro.registrarInvestigador(sinDni), ResultadoRegistro::DatosIncompletos);

    SolicitudRegistro sinAfiliacion = solicitudValida();
    sinAfiliacion.afiliacion.clear();
    EXPECT_EQ(registro.registrarInvestigador(sinAfiliacion), ResultadoRegistro::DatosIncompletos);

    SolicitudRegistro sinCorreo = solicitudValida();
    sinCorreo.correo.clear();
    EXPECT_EQ(registro.registrarInvestigador(sinCorreo), ResultadoRegistro::DatosIncompletos);

    SolicitudRegistro sinContrasena = solicitudValida();
    sinContrasena.contrasena.clear();
    EXPECT_EQ(registro.registrarInvestigador(sinContrasena), ResultadoRegistro::DatosIncompletos);

    EXPECT_EQ(gestor.getTotalUsuarios(), std::size_t{0});
}

TEST(HU01_RegistroTest, IdsSeAsignanDeFormaCorrelativaSinColisionar) {
    GestorUsuarios gestor;
    ServicioRegistro registro(gestor);
    ASSERT_TRUE(gestor.agregarUsuario(std::make_unique<Administrador>(
        7, "Admin", "12345678A", "admin@uco.es", "CICT", "admin123")));

    int id1 = -1;
    int id2 = -1;
    SolicitudRegistro segunda = solicitudValida();
    segunda.correo = "otra@uco.es";

    ASSERT_EQ(registro.registrarInvestigador(solicitudValida(), &id1), ResultadoRegistro::Exito);
    ASSERT_EQ(registro.registrarInvestigador(segunda, &id2), ResultadoRegistro::Exito);
    EXPECT_EQ(id1, 8);
    EXPECT_EQ(id2, 9);
}

}  // namespace
