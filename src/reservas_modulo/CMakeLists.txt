add_library(reservas_modulo
    ModelosReserva.h
    GestorReservasCompat.h
    GestorReservasCompat.cc
)
target_include_directories(reservas_modulo PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../equipos
)
target_link_libraries(reservas_modulo PUBLIC equipos)
