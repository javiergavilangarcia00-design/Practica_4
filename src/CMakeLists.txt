# Modelo comun y una carpeta por historia de usuario
add_subdirectory(comun)
add_subdirectory(usuarios)
add_subdirectory(equipos)
add_subdirectory(reservas)
add_subdirectory(incidencias)

add_subdirectory(hu01)
add_subdirectory(hu05)
add_subdirectory(hu07)
add_subdirectory(hu08)
add_subdirectory(hu10)
add_subdirectory(hu12)
add_subdirectory(hu13)

add_executable(reservas_app main.cc)
target_link_libraries(reservas_app PRIVATE
    usuarios equipos reservas incidencias
    hu01 hu05 hu07 hu08 hu10 hu12 hu13)
