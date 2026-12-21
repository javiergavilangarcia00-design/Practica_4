add_library(equipos
    EstadoEquipo.h
    Equipo.h
    CatalogoEquipos.h
    CatalogoEquipos.cc
)
target_include_directories(equipos PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(equipos PUBLIC comun)
