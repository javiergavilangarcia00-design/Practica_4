add_library(hu01 RegistroUsuarios.h RegistroUsuarios.cc)
target_include_directories(hu01 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu01 PUBLIC comun reservas_modulo)
