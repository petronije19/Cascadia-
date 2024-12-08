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
    client/resource.qrc
    client/main.cpp
    client/mainwindow.h client/mainwindow.cpp
    client/hexagongrid.h client/hexagongrid.cpp
    client/customgraphicsview.h client/customgraphicsview.cpp
    client/hexagon.h client/hexagon.cpp
    client/setupGame.cpp client/setupGame.h
    client/tile.cpp client/tile.h
    client/tileStorage.cpp client/tileStorage.h
    client/board.h client/board.cpp
    client/tiledata.h client/tiledata.cpp
    client/token.h client/token.cpp
    client/game.h client/game.cpp
    client/player.h client/player.cpp
    client/scoring.h client/scoring.cpp
    client/gameGui.h client/gameGui.cpp
    client/generate.h client/generate.cpp
)

target_link_libraries(cascadia Qt6::Core Qt6::Gui Qt6::Widgets)
