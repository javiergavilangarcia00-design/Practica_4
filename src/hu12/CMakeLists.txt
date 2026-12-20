# HU-12: Validacion de usuarios por el administrador
add_library(hu12
    Administrador.h
    Administrador.cc
)
target_include_directories(hu12 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu12 PUBLIC usuarios)
