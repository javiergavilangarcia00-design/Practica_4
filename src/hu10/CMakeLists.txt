# HU-10: Cierre de incidencias y desbloqueo de equipos
add_library(hu10
    ServicioIncidencias.h
    ServicioIncidencias.cc
)
target_include_directories(hu10 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu10 PUBLIC usuarios equipos incidencias comun)
