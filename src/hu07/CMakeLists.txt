add_library(hu07 GestionInventario.h GestionInventario.cc)
target_include_directories(hu07 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu07 PUBLIC equipos incidencias)
