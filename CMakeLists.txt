cmake_minimum_required(VERSION 3.30.0)

project(quizer LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

find_package(raylib REQUIRED)
find_package(nlohmann_json REQUIRED)
  
file(GLOB SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

add_executable(quizer)

target_precompile_headers(quizer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/Common.hpp)
target_include_directories(quizer PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(quizer PUBLIC stdc++exp raylib opengl32 gdi32 winmm nlohmann_json::nlohmann_json)
target_compile_options(quizer PUBLIC -O3 -Wall -Wextra -Wpedantic)
target_sources(quizer PUBLIC ${SOURCES})
