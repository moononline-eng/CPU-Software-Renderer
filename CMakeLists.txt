cmake_minimum_required(VERSION 3.16)
project(softwarerenderer C)

find_package(SDL3 REQUIRED)

add_executable(softwarerenderer main.c)
target_link_libraries(softwarerenderer PRIVATE SDL3::SDL3)