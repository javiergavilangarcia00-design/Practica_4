add_library(hu11 InformesFacturacion.h InformesFacturacion.cc)
target_include_directories(hu11 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu11 PUBLIC equipos reservas_modulo)
