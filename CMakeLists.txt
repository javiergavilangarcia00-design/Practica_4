cmake_minimum_required(VERSION 3.20)
project(ReservasCICT)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Habilita el soporte para tests en CMake y ctest
enable_testing()

add_definitions(-DPROJECT_ROOT="${CMAKE_SOURCE_DIR}")

# Añade los subdirectorios del código fuente y de las pruebas
add_subdirectory(src)
add_subdirectory(tests)