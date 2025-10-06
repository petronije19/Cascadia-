cmake_minimum_required(VERSION 3.16)

project(
    cascadia
    VERSION 1.0
    LANGUAGES C CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Multimedia)

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)

if(ENABLE_COVERAGE)
    message(STATUS "Coverage enabled")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0 --coverage")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -g -O0 --coverage")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} --coverage")
endif()

add_executable(cascadia
    source/mainwindow.ui
    source/resource.qrc
    source/main.cpp
    source/mainwindow.h source/mainwindow.cpp
    source/hexagongrid.h source/hexagongrid.cpp
    source/customgraphicsview.h source/customgraphicsview.cpp
    source/hexagon.h source/hexagon.cpp
    source/setupPlayers.h source/setupPlayers.cpp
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
    source/settings.cpp source/settings.h
    source/lobbyView.h source/lobbyView.cpp
    source/serverservice.h source/serverservice.cpp
    source/clientservice.h source/clientservice.cpp
    source/resultsWindow.h source/resultsWindow.cpp
    source/controller.h source/controller.cpp
    network/server.h network/server.cpp
    network/client.h network/client.cpp
    source/serializable.h
    source/turn.h source/turn.cpp
    common/playerData.h common/playerData.cpp
)

target_link_libraries(cascadia Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network Qt6::Multimedia)
