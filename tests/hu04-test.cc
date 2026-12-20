#include <gtest/gtest.h>

#include "EstadoReserva.h"
#include "GestorReservas.h"
#include "Reserva.h"

namespace {

// --- Bateria 1: Logica unitaria de Reserva ---

TEST(HU04_ReservaUnitTest, SolapamientoDetectaCruceMismoEquipoYFecha) {
    Reserva r(1, 5, 1, "2026-12-23", 10, 12);
    EXPECT_TRUE(r.haySolapamiento(1, "2026-12-23", 11, 13));
    EXPECT_TRUE(r.haySolapamiento(1, "2026-12-23", 10, 12));
    EXPECT_TRUE(r.haySolapamiento(1, "2026-12-23", 9, 11));
    EXPECT_TRUE(r.haySolapamiento(1, "2026-12-23", 9, 14));
}

TEST(HU04_ReservaUnitTest, SolapamientoIgnoraFranjasAdyacentesOtroEquipoOOtraFecha) {
    Reserva r(1, 5, 1, "2026-12-23", 10, 12);
    EXPECT_FALSE(r.haySolapamiento(1, "2026-12-23", 8, 10));
    EXPECT_FALSE(r.haySolapamiento(1, "2026-12-23", 12, 14));
    EXPECT_FALSE(r.haySolapamiento(2, "2026-12-23", 10, 12));
    EXPECT_FALSE(r.haySolapamiento(1, "2026-12-24", 10, 12));
    EXPECT_FALSE(r.haySolapamiento(1, "2026-12-23", 12, 10));
}

TEST(HU04_ReservaUnitTest, CancelarEnLimiteExactoDe24HorasPermitido) {
    Reserva r(1, 5, 1, "2026-12-25", 10, 12);
    EXPECT_TRUE(r.puedeCancelar("2026-12-24", 10));
    EXPECT_TRUE(r.cancelar("2026-12-24", 10));
    EXPECT_EQ(r.getEstado(), EstadoReserva::Cancelada);
    EXPECT_FALSE(r.haySolapamiento(1, "2026-12-25", 10, 12));
}

TEST(HU04_ReservaUnitTest, CancelarCon23HorasYPasadaDevuelveFalse) {
    Reserva r(1, 5, 1, "2026-12-25", 10, 12);
    EXPECT_FALSE(r.puedeCancelar("2026-12-24", 11));
    EXPECT_FALSE(r.cancelar("2026-12-24", 11));
    EXPECT_FALSE(r.cancelar("2026-12-25", 12));
    EXPECT_EQ(r.getEstado(), EstadoReserva::Activa);
}

TEST(HU04_ReservaUnitTest, CancelarDosVecesOEstadoNoActivoDevuelveFalse) {
    Reserva cancelada(1, 5, 1, "2026-12-25", 10, 12, false, EstadoReserva::Cancelada);
    Reserva finalizada(2, 5, 1, "2026-12-25", 10, 12, false, EstadoReserva::Finalizada);
    EXPECT_FALSE(cancelada.cancelar("2026-12-20", 10));
    EXPECT_FALSE(finalizada.cancelar("2026-12-20", 10));
}

TEST(HU04_ReservaUnitTest, ValidacionFechasBisiestoYFranjas) {
    EXPECT_TRUE(Reserva::esFechaValida("2024-02-29"));
    EXPECT_FALSE(Reserva::esFechaValida("2026-02-29"));
    EXPECT_FALSE(Reserva::esFechaValida("2026-13-01"));
    EXPECT_FALSE(Reserva::esFechaValida("26-12-2026"));
    EXPECT_FALSE(Reserva::esFechaValida("2026-12-32"));

    EXPECT_TRUE(Reserva::esFranjaValida(0, 24));
    EXPECT_FALSE(Reserva::esFranjaValida(12, 12));
    EXPECT_FALSE(Reserva::esFranjaValida(14, 12));
    EXPECT_FALSE(Reserva::esFranjaValida(-1, 10));
    EXPECT_FALSE(Reserva::esFranjaValida(10, 25));
}

TEST(HU04_ReservaUnitTest, CalculoAntelacionCruzaCambioDeMesYAnio) {
    Reserva r(1, 5, 1, "2027-01-01", 10, 12);
    EXPECT_TRUE(r.puedeCancelar("2026-12-31", 10));
    EXPECT_FALSE(r.puedeCancelar("2026-12-31", 11));
}

TEST(HU04_ReservaUnitTest, ModificarReservaConDatosInvalidosOCanceladaDevuelveFalse) {
    Reserva r(1, 5, 1, "2026-12-25", 10, 12);
    EXPECT_FALSE(r.modificar("2026-02-30", 10, 12));
    EXPECT_FALSE(r.modificar("2026-12-25", 14, 12));
    ASSERT_TRUE(r.cancelar("2026-12-20", 10));
    EXPECT_FALSE(r.modificar("2026-12-26", 10, 12));
}

// --- Bateria 2: Logica de GestorReservas (HU-04) ---

class HU04_GestorReservasTest : public ::testing::Test {
protected:
    static constexpr const char* kFechaActual = "2026-12-20";
    static constexpr int kHoraActual = 19;

    GestorReservas gestor_;

    void SetUp() override {
        gestor_.agregarReserva(Reserva(101, 5, 1, "2026-12-23", 10, 12));
        gestor_.agregarReserva(Reserva(102, 5, 2, "2026-12-21", 10, 12));
        gestor_.agregarReserva(Reserva(103, 6, 1, "2026-12-23", 12, 14));
    }
};

TEST_F(HU04_GestorReservasTest, CancelarReservaPropiaLiberaFranjaInmediatamente) {
    EXPECT_FALSE(gestor_.franjaDisponible(1, "2026-12-23", 10, 12));
    ASSERT_TRUE(gestor_.cancelarReserva(101, 5, kFechaActual, kHoraActual));
    EXPECT_TRUE(gestor_.franjaDisponible(1, "2026-12-23", 10, 12));
    EXPECT_TRUE(gestor_.agregarReserva(Reserva(104, 6, 1, "2026-12-23", 10, 12)));
}

TEST_F(HU04_GestorReservasTest, CancelarReservaFueraDePlazoDevuelveFalseYMantieneBloqueo) {
    EXPECT_FALSE(gestor_.cancelarReserva(102, 5, kFechaActual, kHoraActual));
    EXPECT_FALSE(gestor_.franjaDisponible(2, "2026-12-21", 10, 12));
}

TEST_F(HU04_GestorReservasTest, CancelarReservaDeOtroUsuarioOInexistenteDevuelveFalse) {
    EXPECT_FALSE(gestor_.cancelarReserva(103, 5, kFechaActual, kHoraActual));
    EXPECT_FALSE(gestor_.cancelarReserva(999, 5, kFechaActual, kHoraActual));
    EXPECT_FALSE(gestor_.franjaDisponible(1, "2026-12-23", 12, 14));
}

TEST_F(HU04_GestorReservasTest, ModificarReservaAFranjaLibreActualizaYLiberaAnterior) {
    ASSERT_TRUE(gestor_.modificarReserva(101, 5, "2026-12-23", 14, 16,
                                         kFechaActual, kHoraActual));
    EXPECT_TRUE(gestor_.franjaDisponible(1, "2026-12-23", 10, 12));
    EXPECT_FALSE(gestor_.franjaDisponible(1, "2026-12-23", 14, 16));
}

TEST_F(HU04_GestorReservasTest, ModificarReservaSolapandoConsigoMismaPermitido) {
    ASSERT_TRUE(gestor_.modificarReserva(101, 5, "2026-12-23", 9, 11,
                                         kFechaActual, kHoraActual));
    EXPECT_TRUE(gestor_.franjaDisponible(1, "2026-12-23", 11, 12));
    EXPECT_FALSE(gestor_.franjaDisponible(1, "2026-12-23", 9, 11));
}

TEST_F(HU04_GestorReservasTest, ModificarReservaConSolapamientoAjenoDevuelveFalse) {
    EXPECT_FALSE(gestor_.modificarReserva(101, 5, "2026-12-23", 11, 13,
                                          kFechaActual, kHoraActual));
    const Reserva* r = gestor_.buscarPorId(101);
    ASSERT_NE(r, nullptr);
    EXPECT_EQ(r->getHoraInicio(), 10);
    EXPECT_EQ(r->getHoraFin(), 12);
}

TEST_F(HU04_GestorReservasTest, ModificarReservaOtroUsuarioFueraPlazoOPasadoDevuelveFalse) {
    EXPECT_FALSE(gestor_.modificarReserva(103, 5, "2026-12-24", 10, 12,
                                          kFechaActual, kHoraActual));
    EXPECT_FALSE(gestor_.modificarReserva(102, 5, "2026-12-24", 10, 12,
                                          kFechaActual, kHoraActual));
    EXPECT_FALSE(gestor_.modificarReserva(101, 5, "2026-12-20", 19, 21,
                                          kFechaActual, kHoraActual));
    ASSERT_TRUE(gestor_.cancelarReserva(101, 5, kFechaActual, kHoraActual));
    EXPECT_FALSE(gestor_.modificarReserva(101, 5, "2026-12-25", 10, 12,
                                          kFechaActual, kHoraActual));
}

TEST_F(HU04_GestorReservasTest, AgregarReservaDuplicadaOSolapadaDevuelveFalse) {
    EXPECT_FALSE(gestor_.agregarReserva(Reserva(101, 6, 3, "2026-12-25", 10, 12)));
    EXPECT_FALSE(gestor_.agregarReserva(Reserva(104, 6, 1, "2026-12-23", 11, 13)));
}

}  // namespace

