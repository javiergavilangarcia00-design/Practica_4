add_executable(test_integracion test_integracion.cpp)
target_link_libraries(test_integracion PRIVATE equipos reservas_modulo incidencias hu01 hu02 hu03 hu04 hu05 hu06 hu07 hu08 hu09 hu10 hu11 hu12 hu13)
add_test(NAME IntegracionV3 COMMAND test_integracion)
