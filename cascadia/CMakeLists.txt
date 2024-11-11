cmake_minimum_required(VERSION 3.16)
project(cascadia)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_subdirectory(server)
add_subdirectory(client)
add_subdirectory(common)
