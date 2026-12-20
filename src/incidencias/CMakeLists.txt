add_library(incidencias
    EstadoEquipo.h
    Incidencia.h
    Incidencia.cc
    GestorIncidencias.h
    GestorIncidencias.cc
)
target_include_directories(incidencias PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(incidencias PUBLIC reservas)