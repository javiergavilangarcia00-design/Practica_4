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

# Pruebas HU-12
add_executable(hu12-test hu12-test.cc)
target_link_libraries(hu12-test PRIVATE GTest::gtest_main usuarios hu12)
gtest_discover_tests(hu12-test)

# Pruebas HU-01
add_executable(hu01-test hu01-test.cc)
target_link_libraries(hu01-test PRIVATE GTest::gtest_main usuarios hu01 hu12)
gtest_discover_tests(hu01-test)

# Pruebas HU-05
add_executable(hu05-test hu05-test.cc)
target_link_libraries(hu05-test PRIVATE GTest::gtest_main usuarios equipos reservas hu05)
gtest_discover_tests(hu05-test)

# Pruebas HU-07
add_executable(hu07-test hu07-test.cc)
target_link_libraries(hu07-test PRIVATE GTest::gtest_main usuarios equipos reservas hu07 hu12)
gtest_discover_tests(hu07-test)

# Pruebas HU-08
add_executable(hu08-test hu08-test.cc)
target_link_libraries(hu08-test PRIVATE GTest::gtest_main usuarios equipos reservas hu08 hu12)
gtest_discover_tests(hu08-test)

# Pruebas HU-10
add_executable(hu10-test hu10-test.cc)
target_link_libraries(hu10-test PRIVATE GTest::gtest_main usuarios equipos reservas incidencias hu10 hu12)
gtest_discover_tests(hu10-test)

# Pruebas HU-13
add_executable(hu13-test hu13-test.cc)
target_link_libraries(hu13-test PRIVATE GTest::gtest_main usuarios equipos reservas incidencias hu08 hu12 hu13)
gtest_discover_tests(hu13-test)
