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

if(MINGW)
    target_link_options(WindowsFetch PRIVATE -static -static-libgcc -static-libstdc++)
elseif(MSVC)
    set_property(TARGET WindowsFetch PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

file(COPY "${PROJECT_SOURCE_DIR}/assets"
     DESTINATION "${CMAKE_BINARY_DIR}")

install(TARGETS WindowsFetch RUNTIME DESTINATION .)
install(FILES assets/logo.txt DESTINATION assets)

set(CPACK_GENERATOR "ZIP")
set(CPACK_PACKAGE_FILE_NAME "${PROJECT_NAME}-${PROJECT_VERSION}-win64")
set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY OFF)
include(CPack)