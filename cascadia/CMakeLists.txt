cmake_minimum_required(VERSION 3.16)

project(cascadia VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Multimedia)

add_subdirectory(source)
add_subdirectory(network)
add_subdirectory(common)

add_executable(cascadia
    source/main.cpp
    source/resource.qrc
)

target_link_libraries(cascadia
    PRIVATE
    source_lib
    network_lib
    common_lib
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    Qt6::Multimedia
)

target_include_directories(cascadia
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/source
    ${CMAKE_CURRENT_SOURCE_DIR}/network
    ${CMAKE_CURRENT_SOURCE_DIR}/common
)