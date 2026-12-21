add_library(hu12 ValidacionUsuarios.h ValidacionUsuarios.cc)
target_include_directories(hu12 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu12 PUBLIC reservas_modulo)
