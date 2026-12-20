# HU-07: Gestion del catalogo de equipos (alta, baja y modificacion)
add_library(hu07
    ServicioCatalogo.h
    ServicioCatalogo.cc
)
target_include_directories(hu07 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu07 PUBLIC usuarios equipos reservas comun)
