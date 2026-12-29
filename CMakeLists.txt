cmake_minimum_required(VERSION 3.20)
project(reaction_wheel_adcs_sil LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(rwsil_demo app/main.cpp)
target_compile_options(rwsil_demo PRIVATE -Wall -Wextra)

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
  DOWNLOAD_EXTRACT_TIMESTAMP FALSE
)
FetchContent_MakeAvailable(googletest)

add_library(rwsil src/plant.cpp src/sensors.cpp src/kalman.cpp src/controller.cpp)
target_link_libraries(rwsil_demo PRIVATE rwsil)
target_include_directories(rwsil PUBLIC include)
target_compile_options(rwsil PRIVATE -Wall -Wextra)

add_executable(rwsil_experiments tools/experiments.cpp)
target_link_libraries(rwsil_experiments PRIVATE rwsil)
target_compile_options(rwsil_experiments PRIVATE -Wall -Wextra)

enable_testing()
add_executable(rwsil_tests tests/smoke_test.cpp tests/plant_test.cpp tests/sensors_test.cpp tests/kalman_test.cpp tests/controller_test.cpp)
target_link_libraries(rwsil_tests PRIVATE rwsil GTest::gtest_main)
target_compile_options(rwsil_tests PRIVATE -Wall -Wextra)

include(GoogleTest)
gtest_discover_tests(rwsil_tests)
