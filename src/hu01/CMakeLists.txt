# HU-01: Registro de usuario en el sistema
add_library(hu01
    ValidadorCorreo.h
    ValidadorCorreo.cc
    ServicioRegistro.h
    ServicioRegistro.cc
)
target_include_directories(hu01 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu01 PUBLIC usuarios comun)
