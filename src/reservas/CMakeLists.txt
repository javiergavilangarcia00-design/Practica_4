add_library(reservas
    EstadoReserva.h
    Reserva.h
    Reserva.cc
    GestorReservas.h
    GestorReservas.cc
)
target_include_directories(reservas PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

