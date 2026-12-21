add_library(hu04 CancelacionReservas.h CancelacionReservas.cc)
target_include_directories(hu04 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu04 PUBLIC reservas_modulo)
