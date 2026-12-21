add_library(hu08 ActualizacionEstado.h ActualizacionEstado.cc)
target_include_directories(hu08 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu08 PUBLIC equipos incidencias)
