# Utilidades compartidas y modelo comun
add_subdirectory(comun)
add_subdirectory(equipos)
add_subdirectory(reservas_modulo)
add_subdirectory(incidencias)

# Una carpeta independiente por cada Historia de Usuario (HU-01 a HU-13)
add_subdirectory(hu01)
add_subdirectory(hu02)
add_subdirectory(hu03)
add_subdirectory(hu04)
add_subdirectory(hu05)
add_subdirectory(hu06)
add_subdirectory(hu07)
add_subdirectory(hu08)
add_subdirectory(hu09)
add_subdirectory(hu10)
add_subdirectory(hu11)
add_subdirectory(hu12)
add_subdirectory(hu13)

set(HU_LIBS hu01 hu02 hu03 hu04 hu05 hu06 hu07 hu08 hu09 hu10 hu11 hu12 hu13)

# Aplicacion principal con interfaz grafica web local clickable (sin Qt/GTK)
add_executable(reservas_app main_gui.cc)
target_link_libraries(reservas_app PRIVATE equipos reservas_modulo incidencias ${HU_LIBS})
if(WIN32)
    target_link_libraries(reservas_app PRIVATE ws2_32)
endif()

# Aplicacion opcional por consola
add_executable(reservas_cli main_cli.cc)
target_link_libraries(reservas_cli PRIVATE equipos reservas_modulo incidencias ${HU_LIBS})
