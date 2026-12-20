# GTest include code for fetch content over the internet
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0
  GIT_SHALLOW    TRUE
  GIT_PROGRESS   TRUE
)
set(FETCHCONTENT_QUIET OFF)
FetchContent_MakeAvailable(googletest)
include(GoogleTest)
# End GTest include code

# Pruebas HU-12 (en la Subtarea 2 añadiremos "usuarios" al final de target_link_libraries)
add_executable(hu12-test hu12-test.cc)
target_link_libraries(hu12-test PRIVATE GTest::gtest_main usuarios)
gtest_discover_tests(hu12-test)

add_executable(hu04-test hu04-test.cc)
target_link_libraries(hu04-test PRIVATE GTest::gtest_main reservas)
gtest_discover_tests(hu04-test)

add_executable(hu06-test hu06-test.cc)
target_link_libraries(hu06-test PRIVATE GTest::gtest_main incidencias)
gtest_discover_tests(hu06-test)