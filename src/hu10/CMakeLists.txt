add_library(hu10 CierreIncidencias.h CierreIncidencias.cc)
target_include_directories(hu10 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu10 PUBLIC equipos incidencias)
