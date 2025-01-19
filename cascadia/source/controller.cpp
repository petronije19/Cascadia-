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

void Controller::createLobby() {
    serverService = new ServerService();

    connect(serverService, &ServerService::clientConnected, lobbyView, &LobbyView::addClientToList);
    connect(serverService, &ServerService::clientDisconnected, lobbyView, &LobbyView::removeClient);
    connect(serverService, &ServerService::serverStopped, mainWindow, &MainWindow::backToMainMenu);

    lobbyView->renderHostView();
    currentPort = serverService->startServer();
    qDebug() << "New port: " << currentPort;

    //TODO: nakaci odmah klijenta za igraca koji je napravio server
    clientService = new ClientService();
    clientService->connectToServer("192.168.185.1", currentPort, "host");

    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
    connect(clientService, &ClientService::messageReceived, lobbyView, &LobbyView::displayMessage);

    connect(lobbyView, &LobbyView::stopServer, serverService, &ServerService::on_stopServerRequested);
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
    Player *player = new Player("Petar");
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

void Controller::startMultiPlayerGame() {

    //dobija od servera:
    // int numOfPlayers = 1;
    // QVector<QString> playerNames;

    // SetupGame *sg = new SetupGame(numOfPlayers, playerNames); //std::?
    // SetupPlayers *sp = new SetupPlayers(playerNames);

    // // Player *player = new Player(0, "Petar");
    // board = new Board(this, backgroundColor, player); //bez player ce biti
    // board->createBoard(1);

    // Game *game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder());

    // svakom igracu se prosledjuju board i game i on sebi iscrtava sledece:
    // GameGui *gameGui = new GameGui(game);
    // gameGui->setupUi();
    // board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}
