# Modelo comun de usuarios (usado por HU-01, HU-12 y siguientes)
add_library(usuarios
    EstadoCuenta.h
    Usuario.h
    Usuario.cc
    Investigador.h
    Tecnico.h
    GestorUsuarios.h
    GestorUsuarios.cc
)
target_include_directories(usuarios PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
