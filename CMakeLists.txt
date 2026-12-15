cmake_minimum_required(VERSION 3.20)
project(reaction_wheel_adcs_sil LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(rwsil_demo app/main.cpp)
target_compile_options(rwsil_demo PRIVATE -Wall -Wextra)
