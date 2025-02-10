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

void Controller::createLobby(const QString &username) {

    m_username = username;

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
    serverService->setHostSocket(clientService->getClient()->getSocket());

    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
}

void Controller::joinLobby() {

    clientService = new ClientService();
    lobbyView->renderConnectToHostView();

    connect(lobbyView, &LobbyView::usernameChanged, this, &Controller::on_usernameChanged);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
    connect(lobbyView, &LobbyView::cancelWaiting, clientService, &ClientService::on_clientDisconnected);

    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::notifyHost);
    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::renderClientWaitingView);
    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
}

void Controller::on_usernameChanged(const QString &username) {
    m_username = username;
}

void Controller::startSinglePlayerGame() {

    m_username = mainWindow->showDialogForUsername();
    if (m_username.isEmpty()) {
        return;
    }

    QVector<Player*> players;
    Player *player = new Player(m_username);
    players.push_back(player);

    Board* board = new Board(mainWindow, mainWindow->getBackgroundColor(), player);
    board->createBoard(1);
    mainWindow->setBoard(board);

    QVector<QString> playerNames;
    playerNames.push_back(m_username);
    SetupGame *sg = new SetupGame(1, playerNames);
    SetupPlayers *sp = new SetupPlayers(players);

    Game *game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder());
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();
    board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());

    //Testiranje serijalizacije:
    // player->print();
    // QVariant serializedPlayer = player->toVariant();
    // Player reconstructedPlayer = Player(*player);
    // reconstructedPlayer.fromVariant(serializedPlayer);
    // reconstructedPlayer.print();
}

void Controller::on_startMultiplayerGame() {

    player = new Player(m_username);
    qDebug() << player->getPlayerId();

    connect(clientService, &ClientService::gameInitialized, this, &Controller::on_gameInitialized);
    connect(clientService, &ClientService::boardReceived, this, &Controller::on_boardReceived);
    connect(clientService, &ClientService::moveReceived, this, &Controller::on_moveReceived);

    if(serverService) {
        startHostGame(player);
    }
    else {
        startClientGame(player);
    }
}

void Controller::startHostGame(Player *player) {

    serverService->addNewPlayer(player);

    QVector<QString> playerNames = serverService->getUsernames();
    qDebug() << "First player: " + playerNames.first();
    qDebug() << "Last player: " + playerNames.last();
    SetupGame *sg = new SetupGame(1, playerNames);

    QVector<Player*> players = serverService->getPlayers();
    qDebug() << "First player ID: ";
    qDebug() <<  players.first()->getPlayerId();
    qDebug() << "Last player ID: ";
    qDebug() << players.last()->getPlayerId();
    SetupPlayers *sp = new SetupPlayers(players);

    board = new Board(mainWindow, mainWindow->getBackgroundColor(), player);
    board->setIsMultiplayer(true);
    board->createBoard(6);
    mainWindow->setBoard(board);

    connect(clientService, &ClientService::messageReceived, board, &Board::on_messageReceived);
    connect(board, &Board::messageEntered, clientService, &ClientService::sendMessageToServer);

    game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder());
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();

    QVector<Hexagon*> hexagons = board->getCurrentHexagons();
    QVector<Token*> tokens = board->getCurrentTokens();

    QVector<Tile> allTiles = sg->allTiles();
    QVector<Tile> currentTiles = sg->currentTiles();
    QVector<QString> allTokens = sg->allTokens();
    QVector<QString> currentTokens = sg->currentTokens();
    QVector<Player*> playerOrder = sp->playerOrder();

    serverService->broadcastInitializedGame(currentTiles, allTiles,
                                            currentTokens, allTokens,
                                            playerOrder);
    serverService->broadcastBoard(hexagons, tokens);

    board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::startClientGame(Player *player) {

    clientService->sendPlayer(player);
}

void Controller::on_boardReceived(QVector<Hexagon*>& hexagons, QVector<Token*>& tokens){

    // za sada se poruka salje ali ne menjamo board, popraviti ako moze da se uopste ne salje poruka
    if(serverService) {
        return;
    }

    qDebug() << "Controller: board info received!";
    board = new Board(mainWindow, mainWindow->getBackgroundColor(), player);
    board->setIsMultiplayer(true);
    board->createBoard(6);
    board->setCurrentHexagons(hexagons);
    board->setCurrentTokens(tokens);
    mainWindow->setBoard(board);

    connect(clientService, &ClientService::messageReceived, board, &Board::on_messageReceived);
    connect(board, &Board::messageEntered, clientService, &ClientService::sendMessageToServer);

    board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::on_gameInitialized(QVector<Tile>& currentTiles, QVector<Tile>& allTiles,
                                    QVector<QString>& currentTokens, QVector<QString>& allTokens,
                                    QVector<Player*>& playerOrder){
    if(serverService) {
        return;
    }

    game = new Game(currentTiles, allTiles,
                    currentTokens, allTokens,
                    board, playerOrder);
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();

    connect(game, &Game::nextTurn, clientService, &ClientService::sendMove);
}

void Controller::on_moveReceived(TileData *placedTileData,
                                 TileData *placedTokenTileData,
                                 QString placedToken,
                                 int playerId,
                                 TileData *newTile,
                                 QString newToken){

}
