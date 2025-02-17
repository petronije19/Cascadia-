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

void Controller::createLobby(const QString &username) {

    m_username = username;

    serverService = new ServerService();

    connect(lobbyView, &LobbyView::startMultiplayerGame, this, [this](){
        //posalji klijentima signal
        serverService->startMultiplayerGame();
        on_startMultiplayerGame();
    });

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

    serverService = nullptr;
    clientService = new ClientService();
    lobbyView->renderConnectToHostView();

    connect(lobbyView, &LobbyView::usernameChanged, this, &Controller::on_usernameChanged);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
    connect(lobbyView, &LobbyView::cancelWaiting, clientService, &ClientService::on_clientDisconnected);

    connect(clientService, &ClientService::startGame, this, &Controller::on_startMultiplayerGame);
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

    connect(clientService, &ClientService::gameInitialized, this, &Controller::on_gameInitialized);
    connect(clientService, &ClientService::boardReceived, this, &Controller::on_boardReceived);
    connect(clientService, &ClientService::moveReceived, this, &Controller::on_moveReceived);

    if(!serverService) {
        startClientGame();
    }
    //TODO: sacekaj signal od klijenta!
    else {
        startHostGame();
    }
}

void Controller::startHostGame() {

    //server vec ima sve username-ove
    QVector<QString> playerNames = serverService->getUsernames();
    qDebug() << "First player: " + playerNames.first();
    qDebug() << "Last player: " + playerNames.last();
    SetupGame *sg = new SetupGame(playerNames.length(), playerNames);

    QVector<Player*> players;
    for (auto playerName : playerNames) {
        Player* player = new Player(playerName);
        players.append(player);
    }
    qDebug() << "First player ID: ";
    qDebug() <<  players.first()->getPlayerId();
    qDebug() << "Last player ID: ";
    qDebug() << players.last()->getPlayerId();

    SetupPlayers *sp = new SetupPlayers(players);

    for (auto player : players) {
        if(player->playerName() == m_username) {
            m_player = player;
        }
    }

    board = new Board(mainWindow, mainWindow->getBackgroundColor(), m_player);
    board->setIsMultiplayer(true);
    board->createBoard(6);
    mainWindow->setBoard(board);

    connect(clientService, &ClientService::messageReceived, board, &Board::on_messageReceived);
    connect(board, &Board::messageEntered, clientService, &ClientService::sendMessageToServer);

    game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder());
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();

    QVector<Token*> currentTokens = board->getCurrentTokens();
    QVector<Tile> allTiles = sg->allTiles();
    QVector<Tile> currentTiles = sg->currentTiles();
    QVector<QString> allTokens = sg->allTokens();
    QVector<QString> currentTokensNames = sg->currentTokens();
    QVector<Player*> playerOrder = sp->playerOrder();

    serverService->broadcastBoard(currentTiles, currentTokensNames, currentTokens);
    serverService->broadcastInitializedGame(allTiles, allTokens, playerOrder);

    board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::startClientGame() {

    lobbyView->renderStartGameView();
}

void Controller::on_boardReceived(QVector<Tile>& currentTiles,
                                  QVector<QString>& currentTokensNames,
                                  QVector<Token*> &currentTokens){

    // za sada se poruka salje ali ne menjamo board, popraviti ako moze da se uopste ne salje poruka
    if(serverService) {
        return;
    }

    qDebug() << "Controller: board info received!";
    //TODO: poslati postojeci player
    Player* player = new Player(m_username);
    board = new Board(mainWindow, mainWindow->getBackgroundColor(), player);
    board->setIsMultiplayer(true);
    board->createBoard(6);
    // board->setCurrentPlayer(player);
    mainWindow->setBoard(board);

    setCurrentTiles(currentTiles);
    setCurrentTokens(currentTokensNames);

    connect(clientService, &ClientService::messageReceived, board, &Board::on_messageReceived);
    connect(board, &Board::messageEntered, clientService, &ClientService::sendMessageToServer);

    qDebug() << board->getCurrentPlayer()->playerName();
    board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::on_gameInitialized(QVector<Tile>& allTiles,
                                    QVector<QString>& allTokens,
                                    QVector<Player*>& playerOrder){
    if(serverService) {
        return;
    }

    for (auto player : playerOrder) {
        if(player->playerName() == m_username) {
            m_player = player;
        }
    }
    game = new Game(m_currentTiles, allTiles,
                    m_currentTokens, allTokens,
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

void Controller::setCurrentTokens(const QVector<QString> &newCurrentTokens) {
    m_currentTokens = newCurrentTokens;
}

void Controller::setCurrentTiles(const QVector<Tile> &newCurrentTiles) {
    m_currentTiles = newCurrentTiles;
}
