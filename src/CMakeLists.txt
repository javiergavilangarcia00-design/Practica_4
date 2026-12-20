# Módulos del proyecto (descomentar en la Subtarea 2 cuando creemos los .h/.cc)
# add_subdirectory(usuarios)

add_subdirectory(usuarios)
add_subdirectory(reservas)

add_executable(reservas_app main.cc)
target_link_libraries(reservas_app PRIVATE usuarios reservas)