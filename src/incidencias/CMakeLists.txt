add_library(incidencias
    Incidencia.h
    GestorIncidencias.h
    GestorIncidencias.cc
)
target_include_directories(incidencias PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../equipos
    ${CMAKE_CURRENT_SOURCE_DIR}/../reservas_modulo
)
target_link_libraries(incidencias PUBLIC equipos reservas_modulo)
