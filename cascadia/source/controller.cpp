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

void Controller::createLobby() {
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
    Player *player = new Player("Petar"); //TODO: dodati u GUI da se kuca username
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
        startClientGame();
    }
}

void Controller::startHostGame() {

    Player *player = new Player("prvi");

    // TODO: dodati usernames za sve igrace u Server
    QVector<QString> playerNames; // = serverService->getUsernames();
    SetupGame *sg = new SetupGame(1, playerNames);

    QVector<Player*> players; // = serverService->getPlayers();
    SetupPlayers *sp = new SetupPlayers(players);

    Board *board = mainWindow->getBoard();
    board = new Board(mainWindow, mainWindow->getBackgroundColor(), player); // salje se svima isto ime...
    board->createBoard(1);

    // TODO: server salje klijentima board, a onda klijenti za sebe crtaju
    // board mora da se serijalizuje

    Game *game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder()); qDebug()<<"prosao game";
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();

    // kontroler mora da posalje serveru serijalizovan potez
    // connect(game, &Game::nextTurn, this, &Controller::processEndTurn);  //serijalizuje se
    // connect(this, &Controller::sendMoveToServer, serverService, &ServerService::broadcastMove);
}

void Controller::startClientGame() {

    Player *player = new Player(m_username);
    // username u clientService je vec podesen prilikom povezivanja na server

    // TODO: tek kad host napravi board, mozda srediti ovo signalom?
    // board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
    // imacemo metodu initializeBoard koja prima serijalizovani board i svaki klijent ga iscrta za sebe
    // connect(clientService, &ClientService::boardReceived, this, &Controller::initializeBoard);

    // kada klijent primi od servera potez, controller ga deserijalizuje i azurira stanje game-a
    // connect(clientService, &ClientService::moveReceived, this, &Controller::processReceivedMove);
}

