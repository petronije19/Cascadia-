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
    source/mainwindow.ui
    source/resource.qrc
    source/main.cpp
    source/mainwindow.h source/mainwindow.cpp
    source/hexagongrid.h source/hexagongrid.cpp
    source/customgraphicsview.h source/customgraphicsview.cpp
    source/hexagon.h source/hexagon.cpp
    source/setupGame.cpp source/setupGame.h
    source/tile.cpp source/tile.h
    source/tileStorage.cpp source/tileStorage.h
    source/board.h source/board.cpp
    source/tiledata.h source/tiledata.cpp
    source/token.h source/token.cpp
    source/game.h source/game.cpp
    source/player.h source/player.cpp
    source/scoring.h source/scoring.cpp
    source/gameGui.h source/gameGui.cpp
    source/generate.h source/generate.cpp
)

target_link_libraries(cascadia Qt6::Core Qt6::Gui Qt6::Widgets)

qt_add_resources(resources resources.qrc)
