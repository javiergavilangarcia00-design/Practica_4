#include <cstddef>
#include <gtest/gtest.h>

#include "EstadoEquipo.h"
#include "EstadoReserva.h"
#include "GestorIncidencias.h"
#include "GestorReservas.h"
#include "Incidencia.h"
#include "Reserva.h"

namespace {

// --- Bateria 1: Logica unitaria de Incidencia y EstadoEquipo ---

TEST(HU06_IncidenciaUnitTest, ConstructorIniciaAbiertaSinResolucion) {
    Incidencia inc(1, 5, 2, "2026-12-20", "Fallo en la fuente de alimentacion");
    EXPECT_EQ(inc.getIdIncidencia(), 1);
    EXPECT_EQ(inc.getIdUsuario(), 5);
    EXPECT_EQ(inc.getIdEquipo(), 2);
    EXPECT_EQ(inc.getFechaReporte(), "2026-12-20");
    EXPECT_EQ(inc.getDescripcion(), "Fallo en la fuente de alimentacion");
    EXPECT_TRUE(inc.getResolucion().empty());
    EXPECT_TRUE(inc.estaAbierta());
}

TEST(HU06_IncidenciaUnitTest, CerrarIncidenciaConResolucionValidaCambiaEstado) {
    Incidencia inc(1, 5, 2, "2026-12-20", "Error de calibracion");
    EXPECT_TRUE(inc.cerrar("Recalibrado y verificado"));
    EXPECT_FALSE(inc.estaAbierta());
    EXPECT_EQ(inc.getResolucion(), "Recalibrado y verificado");
}

TEST(HU06_IncidenciaUnitTest, CerrarIncidenciaConResolucionVaciaOEspaciosDevuelveFalse) {
    Incidencia inc(1, 5, 2, "2026-12-20", "No enciende");
    EXPECT_FALSE(inc.cerrar(""));
    EXPECT_FALSE(inc.cerrar("   \t\n "));
    EXPECT_TRUE(inc.estaAbierta());
    EXPECT_TRUE(inc.getResolucion().empty());
}

TEST(HU06_IncidenciaUnitTest, CerrarIncidenciaDosVecesDevuelveFalse) {
    Incidencia inc(1, 5, 2, "2026-12-20", "Sensor roto");
    ASSERT_TRUE(inc.cerrar("Sensor sustituido"));
    EXPECT_FALSE(inc.cerrar("Otro comentario"));
    EXPECT_EQ(inc.getResolucion(), "Sensor sustituido");
}

TEST(HU06_IncidenciaUnitTest, EstadoEquipoToStringDevuelveTextoEsperado) {
    EXPECT_EQ(estadoEquipoToString(EstadoEquipo::Disponible), "Disponible");
    EXPECT_EQ(estadoEquipoToString(EstadoEquipo::Mantenimiento), "Mantenimiento");
    EXPECT_EQ(estadoEquipoToString(EstadoEquipo::Averiado), "Averiado");
    EXPECT_EQ(estadoEquipoToString(EstadoEquipo::BajaDefinitiva), "Baja definitiva");
}

// --- Bateria 2: Logica de GestorIncidencias e integracion con reservas ---

class HU06_GestorIncidenciasTest : public ::testing::Test {
protected:
    static constexpr const char* kFechaActual = "2026-12-20";
    static constexpr int kHoraActual = 19;

    GestorIncidencias gestorInc_;
    GestorReservas gestorRes_;

    void SetUp() override {
        gestorInc_.registrarEquipo(1, "Microscopio Electronico", EstadoEquipo::Disponible);
        gestorInc_.registrarEquipo(2, "Espectrometro de Masas", EstadoEquipo::Disponible);
        gestorInc_.registrarEquipo(3, "Cromatografo Liquido", EstadoEquipo::BajaDefinitiva);

        gestorRes_.agregarReserva(Reserva(101, 5, 1, "2026-12-23", 10, 12));
        gestorRes_.agregarReserva(Reserva(102, 5, 2, "2026-12-21", 10, 12));
        gestorRes_.agregarReserva(Reserva(103, 6, 1, "2026-12-23", 12, 14));
    }
};

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaRegistraParteYCambiaEquipoAAveriado) {
    const int id = gestorInc_.abrirIncidencia(
        5, 1, kFechaActual, "El haz no enfoca", &gestorRes_, kHoraActual);

    ASSERT_EQ(id, 1);
    const Incidencia* inc = gestorInc_.buscarPorId(id);
    ASSERT_NE(inc, nullptr);
    EXPECT_EQ(inc->getDescripcion(), "El haz no enfoca");
    EXPECT_TRUE(inc->estaAbierta());

    EstadoEquipo estado = EstadoEquipo::Disponible;
    ASSERT_TRUE(gestorInc_.getEstadoEquipo(1, estado));
    EXPECT_EQ(estado, EstadoEquipo::Averiado);
    EXPECT_TRUE(gestorInc_.tieneIncidenciaAbierta(1));
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaBloqueaNuevasReservasDelEquipo) {
    ASSERT_TRUE(gestorInc_.puedeReservarEnFranja(gestorRes_, 1, "2026-12-25", 10, 12));

    ASSERT_GT(gestorInc_.abrirIncidencia(
                  5, 1, kFechaActual, "Fuga de vacio", &gestorRes_, kHoraActual),
              0);

    EXPECT_FALSE(gestorInc_.equipoReservable(1));
    EXPECT_FALSE(gestorInc_.puedeReservarEnFranja(gestorRes_, 1, "2026-12-25", 10, 12));
    // El otro equipo sigue disponible y reservable
    EXPECT_TRUE(gestorInc_.equipoReservable(2));
    EXPECT_TRUE(gestorInc_.puedeReservarEnFranja(gestorRes_, 2, "2026-12-25", 10, 12));
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaCancelaReservasFuturasAfectadas) {
    std::size_t canceladas = 99;
    ASSERT_GT(gestorInc_.abrirIncidencia(
                  5, 1, kFechaActual, "Cortocircuito", &gestorRes_, kHoraActual, &canceladas),
              0);

    EXPECT_EQ(canceladas, std::size_t{2});
    EXPECT_EQ(gestorRes_.buscarPorId(101)->getEstado(), EstadoReserva::Cancelada);
    EXPECT_EQ(gestorRes_.buscarPorId(103)->getEstado(), EstadoReserva::Cancelada);
    // La reserva del equipo 2 no debe tocarse
    EXPECT_EQ(gestorRes_.buscarPorId(102)->getEstado(), EstadoReserva::Activa);
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaNoCancelaReservasPasadas) {
    ASSERT_TRUE(gestorRes_.agregarReserva(Reserva(104, 5, 1, "2026-12-20", 10, 12)));

    std::size_t canceladas = 0;
    ASSERT_GT(gestorInc_.abrirIncidencia(
                  5, 1, kFechaActual, "Aviso tras uso", &gestorRes_, kHoraActual, &canceladas),
              0);

    EXPECT_EQ(canceladas, std::size_t{2});
    EXPECT_EQ(gestorRes_.buscarPorId(104)->getEstado(), EstadoReserva::Activa);
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaCancelaReservaQueEmpiezaEnHoraActual) {
    ASSERT_TRUE(gestorRes_.agregarReserva(Reserva(105, 5, 1, "2026-12-20", 19, 21)));

    std::size_t canceladas = 0;
    ASSERT_GT(gestorInc_.abrirIncidencia(
                  5, 1, kFechaActual, "Averia al iniciar", &gestorRes_, kHoraActual, &canceladas),
              0);

    EXPECT_EQ(canceladas, std::size_t{3});
    EXPECT_EQ(gestorRes_.buscarPorId(105)->getEstado(), EstadoReserva::Cancelada);
}

TEST_F(HU06_GestorIncidenciasTest, AbrirSegundaIncidenciaEnEquipoAveriadoAsignaIdDistinto) {
    const int id1 = gestorInc_.abrirIncidencia(5, 1, kFechaActual, "Fallo 1", &gestorRes_, kHoraActual);
    const int id2 = gestorInc_.abrirIncidencia(6, 1, kFechaActual, "Fallo 2", &gestorRes_, kHoraActual);

    EXPECT_EQ(id1, 1);
    EXPECT_EQ(id2, 2);
    EXPECT_EQ(gestorInc_.listarPorEquipo(1).size(), std::size_t{2});
    EXPECT_EQ(gestorInc_.listarAbiertas().size(), std::size_t{2});
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaSinGestorReservasFuncionaYCambiaEstado) {
    const int id = gestorInc_.abrirIncidencia(5, 2, kFechaActual, "Lampara fundida");
    EXPECT_EQ(id, 1);
    EXPECT_FALSE(gestorInc_.equipoReservable(2));
    EXPECT_EQ(gestorRes_.buscarPorId(102)->getEstado(), EstadoReserva::Activa);
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaConDescripcionVaciaOEspaciosFalla) {
    EXPECT_EQ(gestorInc_.abrirIncidencia(5, 1, kFechaActual, "", &gestorRes_, kHoraActual), -1);
    EXPECT_EQ(gestorInc_.abrirIncidencia(5, 1, kFechaActual, "   \t\n ", &gestorRes_, kHoraActual), -1);

    EXPECT_TRUE(gestorInc_.equipoReservable(1));
    EXPECT_FALSE(gestorInc_.tieneIncidenciaAbierta(1));
    EXPECT_EQ(gestorInc_.getTotalIncidencias(), std::size_t{0});
    EXPECT_EQ(gestorRes_.buscarPorId(101)->getEstado(), EstadoReserva::Activa);
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaConFechaOHoraInvalidaFalla) {
    EXPECT_EQ(gestorInc_.abrirIncidencia(5, 1, "2026-02-29", "Fallo", &gestorRes_, 12), -1);
    EXPECT_EQ(gestorInc_.abrirIncidencia(5, 1, kFechaActual, "Fallo", &gestorRes_, 24), -1);
    EXPECT_EQ(gestorInc_.abrirIncidencia(5, 1, kFechaActual, "Fallo", &gestorRes_, -1), -1);
    EXPECT_TRUE(gestorInc_.equipoReservable(1));
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaEnEquipoInexistenteOBajaDefinitivaFalla) {
    EXPECT_EQ(gestorInc_.abrirIncidencia(5, 99, kFechaActual, "Fallo", &gestorRes_, kHoraActual), -1);
    EXPECT_EQ(gestorInc_.abrirIncidencia(5, 3, kFechaActual, "Fallo", &gestorRes_, kHoraActual), -1);
    EXPECT_EQ(gestorInc_.getTotalIncidencias(), std::size_t{0});
    EXPECT_FALSE(gestorInc_.equipoReservable(3));
}

TEST_F(HU06_GestorIncidenciasTest, AbrirIncidenciaConUsuarioInvalidoFalla) {
    EXPECT_EQ(gestorInc_.abrirIncidencia(0, 1, kFechaActual, "Fallo", &gestorRes_, kHoraActual), -1);
    EXPECT_EQ(gestorInc_.abrirIncidencia(-3, 1, kFechaActual, "Fallo", &gestorRes_, kHoraActual), -1);
    EXPECT_TRUE(gestorInc_.equipoReservable(1));
}

}  // namespace