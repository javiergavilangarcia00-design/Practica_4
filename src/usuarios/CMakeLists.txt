add_library(usuarios
    EstadoCuenta.h
    Usuario.h
    Usuario.cc
    Investigador.h
    GestorUsuarios.h
    GestorUsuarios.cc
    Administrador.h
    Administrador.cc
)
target_include_directories(usuarios PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})