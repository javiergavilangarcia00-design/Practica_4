add_library(hu09 SesionUsoReal.h SesionUsoReal.cc)
target_include_directories(hu09 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu09 PUBLIC reservas_modulo)
