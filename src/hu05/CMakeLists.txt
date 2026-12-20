# HU-05: Solicitud de supervision tecnica
add_library(hu05
    ServicioSupervision.h
    ServicioSupervision.cc
)
target_include_directories(hu05 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu05 PUBLIC usuarios equipos reservas)
