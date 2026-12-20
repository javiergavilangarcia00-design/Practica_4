# HU-13: Sistema de notificaciones automaticas
add_library(hu13
    Notificador.h
    Notificador.cc
    ServicioNotificaciones.h
    ServicioNotificaciones.cc
)
target_include_directories(hu13 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu13 PUBLIC usuarios equipos reservas)
