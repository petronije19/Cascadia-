cmake_minimum_required(VERSION 3.16)

project(
    cascadia
    VERSION 1.0
    LANGUAGES C CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_AUTOUIC_SEARCH_PATHS
    ${CMAKE_CURRENT_SOURCE_DIR}/views
)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Multimedia)

add_executable(cascadia
    main.cpp
    resource.qrc

    common/serializable.h
    common/turn.h
    common/turn.cpp
    common/playerData.h
    common/playerData.cpp

    controller/serverService.h
    controller/serverService.cpp
    controller/clientService.h
    controller/clientService.cpp
    controller/controller.h
    controller/controller.cpp
    controller/setupPlayers.h
    controller/setupPlayers.cpp
    controller/setupGame.h
    controller/setupGame.cpp

    game/board/hexagonGrid.h
    game/board/hexagonGrid.cpp
    game/board/hexagon.h
    game/board/hexagon.cpp
    game/board/board.h
    game/board/board.cpp

    game/engine/game.h
    game/engine/game.cpp
    game/engine/scoring.h
    game/engine/scoring.cpp

    game/entities/tile.h
    game/entities/tile.cpp
    game/entities/tileData.h
    game/entities/tileData.cpp
    game/entities/tileStorage.h
    game/entities/tileStorage.cpp
    game/entities/token.h
    game/entities/token.cpp
    game/entities/player.h
    game/entities/player.cpp

    network/server.h
    network/server.cpp
    network/client.h
    network/client.cpp

    views/mainwindow.ui
    views/mainWindow.h
    views/mainWindow.cpp
    views/lobbyView.h
    views/lobbyView.cpp
    views/resultsWindow.h
    views/resultsWindow.cpp
    views/customGraphicsView.h
    views/customGraphicsView.cpp
    views/gameGui.h
    views/gameGui.cpp
    views/settings.h
    views/settings.cpp
)

target_include_directories(cascadia PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/common
    ${CMAKE_CURRENT_SOURCE_DIR}/controller
    ${CMAKE_CURRENT_SOURCE_DIR}/game/board
    ${CMAKE_CURRENT_SOURCE_DIR}/game/engine
    ${CMAKE_CURRENT_SOURCE_DIR}/game/entities
    ${CMAKE_CURRENT_SOURCE_DIR}/network
    ${CMAKE_CURRENT_SOURCE_DIR}/views
)

target_link_libraries(cascadia Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network Qt6::Multimedia)
