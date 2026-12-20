add_subdirectory(usuarios)
add_subdirectory(reservas)
add_subdirectory(incidencias)

add_executable(reservas_app main.cc)
target_link_libraries(reservas_app PRIVATE usuarios reservas incidencias)