add_library(hu03 GestionReservas.h GestionReservas.cc)
target_include_directories(hu03 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu03 PUBLIC equipos reservas_modulo)
