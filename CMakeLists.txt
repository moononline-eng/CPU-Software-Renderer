cmake_minimum_required(VERSION 3.16)
project(softwarerenderer C)

find_package(SDL3 QUIET CONFIG)

if(NOT SDL3_FOUND)
    message(STATUS "System SDL3 not found, using external/SDL3")
    add_subdirectory(external/SDL3 EXCLUDE_FROM_ALL)
endif()

add_executable(softwarerenderer
    src/main.c
    src/display.c
    src/draw.c
    src/fire.c
    src/vector.c
)
target_link_libraries(softwarerenderer PRIVATE SDL3::SDL3 m)