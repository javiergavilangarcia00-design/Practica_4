cmake_minimum_required(VERSION 3.20)
project(ReservasCICT)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

enable_testing()
add_definitions(-DPROJECT_ROOT="${CMAKE_SOURCE_DIR}")

add_subdirectory(src)
add_subdirectory(tests)
