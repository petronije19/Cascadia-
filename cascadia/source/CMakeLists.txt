set(CMAKE_AUTOUIC ON)

set(SOURCE_HEADERS
    mainwindow.h
    hexagongrid.h
    customgraphicsview.h
    hexagon.h
    setupPlayers.h
    setupGame.h
    tile.h
    tileStorage.h
    board.h
    tiledata.h
    token.h
    game.h
    player.h
    scoring.h
    gameGui.h
    settings.h
    lobbyView.h
    serverservice.h
    clientservice.h
    resultsWindow.h
    controller.h
    serializable.h
    turn.h
)

set(SOURCE_SOURCES
    mainwindow.cpp
    hexagongrid.cpp
    customgraphicsview.cpp
    hexagon.cpp
    setupPlayers.cpp
    setupGame.cpp
    tile.cpp
    tileStorage.cpp
    board.cpp
    tiledata.cpp
    token.cpp
    game.cpp
    player.cpp
    scoring.cpp
    gameGui.cpp
    settings.cpp
    lobbyView.cpp
    serverservice.cpp
    clientservice.cpp
    resultsWindow.cpp
    controller.cpp
    turn.cpp
)

set(SOURCE_UI
    mainwindow.ui
)

add_library(source_lib
    ${SOURCE_HEADERS}
    ${SOURCE_SOURCES}
    ${SOURCE_UI}
)

target_link_libraries(source_lib
    PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network Qt6::Multimedia
)

target_include_directories(source_lib
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)
