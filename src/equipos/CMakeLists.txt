# Modelo comun de equipos y catalogo (usado por HU-05, 07, 08, 10 y 13)
add_library(equipos
    EstadoEquipo.h
    Equipo.h
    Equipo.cc
    CatalogoEquipos.h
    CatalogoEquipos.cc
)
target_include_directories(equipos PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(equipos PUBLIC comun)
