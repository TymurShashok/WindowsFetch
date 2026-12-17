cmake_minimum_required(VERSION 3.10.0)
project(FastFetch VERSION 0.1.0 LANGUAGES C CXX)

add_executable("WindowsFetch" src/main.cpp
    src/terminalRenderer.cpp
    src/asciiArtLoader.cpp
    include/asciiArtLoader.hpp
    include/ansiColor.hpp
    include/terminalRenderer.hpp
    include/cursor.hpp)

target_include_directories(WindowsFetch PRIVATE ${PROJECT_SOURCE_DIR}/include) 

target_link_libraries(WindowsFetch PRIVATE dxgi)

file(COPY "${PROJECT_SOURCE_DIR}/assets"
    DESTINATION "${CMAKE_BINARY_DIR}")