cmake_minimum_required(VERSION 3.16)

project(Anatidae LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# speed flags
set(CMAKE_CXX_FLAGS_RELEASE "-03 -DNDEBUG")

find_package(raylib CONFIG REQUIRED)

add_executable(Anatidae
    src/main.cpp
    src/engine/board_representation/board.cpp
    src/renderer/renderer.cpp
    src/uci/uci.cpp
)

target_include_directories(Anatidae PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(Anatidae PRIVATE raylib)