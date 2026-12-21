add_library(hu06 AperturaIncidencias.h AperturaIncidencias.cc)
target_include_directories(hu06 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu06 PUBLIC equipos incidencias reservas_modulo)
