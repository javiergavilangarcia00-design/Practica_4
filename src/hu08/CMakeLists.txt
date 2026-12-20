# HU-08: Actualizacion manual del estado del equipamiento
add_library(hu08
    ServicioEstadoEquipos.h
    ServicioEstadoEquipos.cc
)
target_include_directories(hu08 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu08 PUBLIC usuarios equipos comun)
