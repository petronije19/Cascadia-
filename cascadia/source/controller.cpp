#include "controller.h"

Controller::Controller(QObject *parent)
    : QObject(parent) {

    serverService = nullptr;
    clientService = nullptr;

    mainWindow = new MainWindow();
    mainWindow->setController(this);
    mainWindow->show();

    lobbyView = new LobbyView(mainWindow);
    lobbyView->setPort(currentPort);

    connect(lobbyView, &LobbyView::startMultiplayerGame, this, &Controller::on_startMultiplayerGame);
}

Controller::~Controller() {
    // delete mainWindow;
}

//dobija username od servera kada host klikne start game

// 1.povezivanje svih igraca
// 2.SetupGame i SetupPlayers
// 3.napraviti board
// 4.napraviti game
// 5.svaki igrac:
//      dobija board, game
//      pravi gameGui
//      crta grid

/*void Controller::createLobby() {
    serverService = new ServerService();

    connect(serverService, &ServerService::clientConnected, lobbyView, &LobbyView::addClientToList);
    connect(serverService, &ServerService::clientDisconnected, lobbyView, &LobbyView::removeClient);
    connect(serverService, &ServerService::serverStopped, mainWindow, &MainWindow::backToMainMenu);
    connect(lobbyView, &LobbyView::stopServer, serverService, &ServerService::on_stopServerRequested);

    lobbyView->renderHostView();
    currentPort = serverService->startServer();
    qDebug() << "New port: " << currentPort;

    //TODO: nakaci odmah klijenta za igraca koji je napravio server
    clientService = new ClientService();
    clientService->connectToServer("192.168.185.1", currentPort, "host");

    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
    connect(clientService, &ClientService::messageReceived, lobbyView, &LobbyView::displayMessage);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
    connect(lobbyView, &LobbyView::messageEntered, clientService, &ClientService::sendMessageToServer);

}*/

//izmena 30.01.2025.
void Controller::createLobby(const QString &username) {
    serverService = new ServerService();

    connect(serverService, &ServerService::clientConnected, lobbyView, &LobbyView::addClientToList);
    connect(serverService, &ServerService::clientDisconnected, lobbyView, &LobbyView::removeClient);
    connect(serverService, &ServerService::serverStopped, mainWindow, &MainWindow::backToMainMenu);
    connect(lobbyView, &LobbyView::stopServer, serverService, &ServerService::on_stopServerRequested);

    lobbyView->renderHostView();
    currentPort = serverService->startServer();
    qDebug() << "New port: " << currentPort;

    clientService = new ClientService();
    clientService->connectToServer("192.168.185.1", currentPort, username);

    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
    connect(clientService, &ClientService::messageReceived, lobbyView, &LobbyView::displayMessage);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
    connect(lobbyView, &LobbyView::messageEntered, clientService, &ClientService::sendMessageToServer);
}


void Controller::joinLobby() {

    clientService = new ClientService();
    lobbyView->renderConnectToHostView();

    connect(lobbyView, &LobbyView::usernameChanged, this, &Controller::on_usernameChanged);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
    connect(lobbyView, &LobbyView::cancelWaiting, clientService, &ClientService::on_clientDisconnected);
    connect(lobbyView, &LobbyView::messageEntered, clientService, &ClientService::sendMessageToServer);

    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::notifyHost);
    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::renderClientWaitingView);
    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
    connect(clientService, &ClientService::messageReceived, lobbyView, &LobbyView::displayMessage);

}

void Controller::on_usernameChanged(const QString &username) {
    m_username = username;
}

void Controller::startSinglePlayerGame() {

    QVector<Player*> players;
    Player *player = new Player("Petar"); //TODO: dodati u GUI MessageBox za username
    players.push_back(player);

    Board *board = mainWindow->getBoard();
    board = new Board(mainWindow, mainWindow->getBackgroundColor(), player);
    board->createBoard(1);

    QVector<QString> playerNames;
    playerNames.push_back("Petar");
    SetupGame *sg = new SetupGame(1, playerNames);
    SetupPlayers *sp = new SetupPlayers(players);

    Game *game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder());
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();
    board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::on_startMultiplayerGame() {

    if(serverService) {

        startHostGame();
    }
    else {
        connect(clientService, &ClientService::addNewPlayer, this, &Controller::on_addNewPlayer);
        startClientGame();
    }
}

void Controller::startHostGame() {

    Player *player = new Player(m_username);
    //TODO: serverService->addHostPlayer(player);

    QVector<QString> playerNames = serverService->getUsernames();
    SetupGame *sg = new SetupGame(1, playerNames);

    QVector<Player*> players; // = serverService->getPlayers();
    players.append(player); // dok ne napisemo ovo iznad
    SetupPlayers *sp = new SetupPlayers(players);

    Board *board = mainWindow->getBoard();
    board = new Board(mainWindow, mainWindow->getBackgroundColor(), player); // salje se svima isto ime...
    board->setIsMultiplayer(true);
    board->createBoard(6);

    Game *game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder());
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();

    // moze se dodati &hexagons ako se izmeni geter da vraca QVector<Hexagon*>& umesto QVector<Hexagon*>
    QVector<Hexagon*> hexagons = board->getCurrentHexagons();
    QVector<Token*> tokens = board->getCurrentTokens();

    QVector<Tile> allTiles = sg->allTiles();
    QVector<QString> allTokens = sg->allTokens();
    QVector<Player*> playerOrder = sp->playerOrder();

    serverService->broadcastBoard(hexagons, tokens);
    serverService->broadcastInitializedGame(allTiles, allTokens, playerOrder);

    connect(game, &Game::nextTurn, serverService, &ServerService::broadcastMove);

    board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::startClientGame() {

    Player *player = new Player(m_username);

    // emit addNewPlayer(player); //signal koji hvata serverService

    //lokalni kontroler pravi lokalni game na osnovu toga sto je poslao server
    connect(clientService, &ClientService::gameInitialized, this, &Controller::on_gameInitialized);

    connect(clientService, &ClientService::boardReceived, this, &Controller::on_boardReceived);

    // lokalni kontroler menja stanje
    connect(clientService, &ClientService::moveReceived, this, &Controller::on_moveReceived);
}

void Controller::on_gameInitialized(){


}

void Controller::on_boardReceived(){

    // board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::on_moveReceived(){


}

void Controller::on_addNewPlayer(){


}
