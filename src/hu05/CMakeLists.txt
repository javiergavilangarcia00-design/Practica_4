add_library(hu05 SupervisionTecnica.h SupervisionTecnica.cc)
target_include_directories(hu05 PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hu05 PUBLIC equipos)
