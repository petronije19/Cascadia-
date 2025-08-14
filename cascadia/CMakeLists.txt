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

    common/Serializable.h
    common/Turn.h
    common/Turn.cpp
    common/PlayerData.h
    common/PlayerData.cpp

    controller/ServerService.h
    controller/ServerService.cpp
    controller/ClientService.h
    controller/ClientService.cpp
    controller/Controller.h
    controller/Controller.cpp
    controller/SetupPlayers.h
    controller/SetupPlayers.cpp
    controller/SetupGame.h
    controller/SetupGame.cpp

    game/board/HexagonGrid.h
    game/board/HexagonGrid.cpp
    game/board/Hexagon.h
    game/board/Hexagon.cpp
    game/board/Board.h
    game/board/Board.cpp

    game/engine/Game.h
    game/engine/Game.cpp
    game/engine/Scoring.h
    game/engine/Scoring.cpp

    game/entities/Tile.h
    game/entities/Tile.cpp
    game/entities/TileData.h
    game/entities/TileData.cpp
    game/entities/TileStorage.h
    game/entities/TileStorage.cpp
    game/entities/Token.h
    game/entities/Token.cpp
    game/entities/Player.h
    game/entities/Player.cpp

    network/Server.h
    network/Server.cpp
    network/Client.h
    network/Client.cpp

    views/MainWindow.ui
    views/MainWindow.h
    views/MainWindow.cpp
    views/LobbyView.h
    views/LobbyView.cpp
    views/ResultsWindow.h
    views/ResultsWindow.cpp
    views/CustomGraphicsView.h
    views/CustomGraphicsView.cpp
    views/GameGui.h
    views/GameGui.cpp
    views/Settings.h
    views/Settings.cpp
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
