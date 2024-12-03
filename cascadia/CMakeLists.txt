cmake_minimum_required(VERSION 3.16)

project(
    cascadia
    VERSION 1.0
    LANGUAGES C CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_executable(cascadia
    client/mainwindow.ui
    client/main.cpp
    client/mainwindow.h client/mainwindow.cpp
    client/hexagongrid.h client/hexagongrid.cpp
    client/customgraphicsview.h client/customgraphicsview.cpp
    client/hexagon.h client/hexagon.cpp
    client/resource.qrc
)

target_link_libraries(cascadia Qt6::Core Qt6::Gui Qt6::Widgets)
