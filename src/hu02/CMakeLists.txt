add_library(hu02 ConsultaCatalogo.h ConsultaCatalogo.cc)
target_include_directories(hu02 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu02 PUBLIC comun equipos reservas_modulo)
