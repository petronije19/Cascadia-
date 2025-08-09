#include "controller.h"

#include "../common/playerData.h"

Controller::Controller(QObject *parent) : QObject(parent)
{
    mainWindow = new MainWindow();
    mainWindow->setController(this);
    mainWindow->show();

    lobbyView = new LobbyView(mainWindow);
    lobbyView->setPort(currentPort);
}

Controller::~Controller()
{
    if (game)
    {
        delete game;
        game = nullptr;
    }
    if (board)
    {
        delete board;
        board = nullptr;
    }
    if (sg)
    {
        delete sg;
        sg = nullptr;
    }

    qDeleteAll(m_playerOrder);
    m_playerOrder.clear();

    if (lobbyView)
    {
        delete lobbyView;
        lobbyView = nullptr;
    }

    if (mainWindow)
    {
        delete mainWindow;
        mainWindow = nullptr;
    }
}

// dobija username od servera kada host klikne start game

// 1.povezivanje svih igraca
// 2.SetupGame i SetupPlayers
// 3.napraviti board
// 4.napraviti game
// 5.svaki igrac:
//      dobija board, game
//      pravi gameGui
//      crta grid

void Controller::createLobby(const QString &username)
{
    m_username = username;

    serverService = new ServerService(this);

    connect(lobbyView, &LobbyView::startMultiplayerGame, this,
            [this]()
            {
                // posalji klijentima signal
                serverService->startMultiplayerGame();
                on_startMultiplayerGame();
            });

    connect(serverService, &ServerService::clientConnected, lobbyView, &LobbyView::addClientToList);
    connect(serverService, &ServerService::clientDisconnected, lobbyView, &LobbyView::removeClient);
    connect(serverService, &ServerService::serverStopped, mainWindow, &MainWindow::backToMainMenu);
    connect(lobbyView, &LobbyView::stopServer, serverService,
            &ServerService::on_stopServerRequested);

    currentPort = serverService->startServer();
    // qDebug() << "New port: " << currentPort;

    QString ipAddress = serverService->getIpAddress();
    lobbyView->setIpAddress(ipAddress);
    lobbyView->renderHostView();

    clientService = new ClientService(this);
    clientService->connectToServer(ipAddress, currentPort, username);
    serverService->setHostSocket(clientService->getClient()->getSocket());

    connect(clientService, &ClientService::disconnectedFromServer, lobbyView,
            &LobbyView::returnToMainMenu);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
}

void Controller::joinLobby()
{
    serverService = nullptr;
    clientService = new ClientService();
    lobbyView->renderConnectToHostView();

    connect(lobbyView, &LobbyView::usernameChanged, this, &Controller::on_usernameChanged);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
    connect(lobbyView, &LobbyView::cancelWaiting, clientService,
            &ClientService::on_clientDisconnected);

    connect(clientService, &ClientService::startGame, this, &Controller::on_startMultiplayerGame);
    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::notifyHost);
    connect(clientService, &ClientService::connectedToServer, lobbyView,
            &LobbyView::renderClientWaitingView);
    connect(clientService, &ClientService::disconnectedFromServer, lobbyView,
            &LobbyView::returnToMainMenu);
}

void Controller::on_usernameChanged(const QString &username)
{
    m_username = username;
}

void Controller::startSinglePlayerGame()
{
    m_username = mainWindow->showDialogForUsername();
    if (m_username.isEmpty())
    {
        return;
    }

    QVector<Player *> players;
    Player           *player = new Player(m_username);
    players.push_back(player);

    Board *board = new Board(mainWindow, mainWindow->getBackgroundColor(), player);
    board->createBoard(1);
    mainWindow->setBoard(board);

    QVector<QString> playerNames;
    playerNames.push_back(m_username);
    sg               = new SetupGame(1, playerNames);
    SetupPlayers *sp = new SetupPlayers(players, this);

    Game *game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(),
                          board, sp->playerOrder());
    GameGui *gameGui = new GameGui(game, this);
    gameGui->setupUi();
    board->showGrid(player->hexagonGrid());
}

void Controller::on_startMultiplayerGame()
{
    connect(clientService, &ClientService::playersReceived, this, &Controller::on_playersReceived);
    connect(clientService, &ClientService::gameInitialized, this, &Controller::on_gameInitialized);
    connect(clientService, &ClientService::moveReceived, this, &Controller::on_moveReceived);
    connect(clientService, &ClientService::tokensChanged, this, &Controller::on_tokensChanged);
    connect(clientService, &ClientService::tokenBagReceived, this,
            &Controller::on_tokenBagReceived);

    if (!serverService)
    {
        startClientGame();
    }
    else
    {
        startHostGame();
    }
}

void Controller::startHostGame()
{
    // server vec ima sve username-ove
    QVector<QString> playerNames = serverService->getUsernames();
    // qDebug() << "First player: " + playerNames.first();
    // qDebug() << "Last player: " + playerNames.last();
    sg = new SetupGame(playerNames.length(), playerNames);

    QVector<Player *> players;
    for (auto &playerName : playerNames)
    {
        Player *player = new Player(playerName);
        players.append(player);
    }
    // qDebug() << "First player ID: ";
    // qDebug() << players.first()->playerName();
    // qDebug() << "Last player ID: ";
    // qDebug() << players.last()->playerName();

    SetupPlayers *sp = new SetupPlayers(players);

    for (auto player : players)
    {
        if (player->playerName() == m_username)
        {
            m_player = player;
        }
    }

    board = new Board(mainWindow, mainWindow->getBackgroundColor(), m_player);
    board->setIsMultiplayer(true);
    board->createBoard(6);
    board->setCurrentPlayer(m_player);
    mainWindow->setBoard(board);

    connect(clientService, &ClientService::messageReceived, board, &Board::on_messageReceived);
    connect(board, &Board::messageEntered, clientService, &ClientService::sendMessageToServer);

    game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board,
                    sp->playerOrder());
    game->setCurrentPlayer(m_player);

    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();

    connect(game, &Game::turnStart, board, &Board::on_turnStart);
    connect(game, &Game::nextTurn, clientService, &ClientService::sendMove);
    connect(game, &Game::duplicateReplaced, clientService, &ClientService::sendTokens);
    connect(game, &Game::tokensReplaced, clientService, &ClientService::sendTokens);
    connect(game, &Game::tokensShuffled, clientService, &ClientService::sendAllTokens);

    m_playerOrder = sp->playerOrder();
    if (m_playerOrder[0]->getPlayerId() != m_player->getPlayerId())
        board->lock();
    board->showGrid(m_player->hexagonGrid());

    QVector<PlayerData> playerDataList;
    for (const auto &player : m_playerOrder)
    {
        PlayerData playerData(player->getPlayerId(), player->playerName(),
                              player->getCentralTiles());
        playerDataList.append(playerData);
    }
    serverService->broadcastPlayer(playerDataList);

    // klijenti salju da su primili sve info i onda im server kaze da pokrenu igru
    connect(this, &Controller::playersReceived, clientService, &ClientService::sendPlayersReceived);
    connect(serverService, &ServerService::allPlayersReceived, this, &Controller::initialize);

    // board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::initialize()
{
    QVector<Token *> currentTokens      = board->getCurrentTokens();
    QVector<Tile>    allTiles           = sg->allTiles();
    QVector<Tile>    currentTiles       = sg->currentTiles();
    QVector<QString> allTokens          = sg->allTokens();
    QVector<QString> currentTokensNames = sg->currentTokens();

    serverService->broadcastInitializedGame(allTiles, allTokens, currentTiles, currentTokensNames,
                                            currentTokens);
}

void Controller::setClientService(ClientService *newClientService)
{
    clientService = newClientService;
}

void Controller::setServerService(ServerService *newServerService)
{
    serverService = newServerService;
}

ClientService *Controller::getClientService() const
{
    return clientService;
}

ServerService *Controller::getServerService() const
{
    return serverService;
}

void Controller::startClientGame()
{
    lobbyView->renderStartGameView();
}

void Controller::on_playersReceived(QVector<PlayerData> &playerDataList)
{
    for (const auto &playerData : playerDataList)
    {
        QString           playerName = playerData.getPlayerName();
        QVector<TileData> tiles      = playerData.getCentralTiles();

        Player *player = new Player(playerData.getPlayerId(), playerName, tiles);
        m_playerOrder.append(player);

        if (m_username == playerName)
        {
            m_player = player;
        }

        // qDebug() << playerName;
        // qDebug() << tiles[0].getAnimals();
    }

    emit playersReceived();
}

void Controller::on_gameInitialized(QVector<Tile> &allTiles, QVector<QString> &allTokens,
                                    QVector<Tile>    &currentTiles,
                                    QVector<QString> &currentTokensNames)
{
    if (serverService)
    {
        return;
    }

    // qDebug() << "Controller: game info received!";
    board = new Board(mainWindow, mainWindow->getBackgroundColor(), m_player);
    board->setIsMultiplayer(true);
    board->createBoard(6);
    board->setCurrentPlayer(m_player);
    mainWindow->setBoard(board);
    if (m_playerOrder[0]->getPlayerId() != m_player->getPlayerId())
        board->lock();
    else
        m_player->setMyTurn(true);
    board->showGrid(m_player->hexagonGrid());

    setCurrentTiles(currentTiles);
    setCurrentTokens(currentTokensNames);

    connect(clientService, &ClientService::messageReceived, board, &Board::on_messageReceived);
    connect(board, &Board::messageEntered, clientService, &ClientService::sendMessageToServer);

    // qDebug() << board->getCurrentPlayer()->playerName();

    QVector<Tile>    m_allTiles  = allTiles;
    QVector<QString> m_allTokens = allTokens;

    game = new Game(m_currentTiles, m_allTiles, m_currentTokens, m_allTokens, board, m_playerOrder);

    game->setCurrentPlayer(m_player);

    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();

    connect(game, &Game::turnStart, board, &Board::on_turnStart);
    connect(game, &Game::nextTurn, clientService, &ClientService::sendMove);
    connect(game, &Game::duplicateReplaced, clientService, &ClientService::sendTokens);
    connect(game, &Game::tokensReplaced, clientService, &ClientService::sendTokens);
    connect(game, &Game::tokensShuffled, clientService, &ClientService::sendAllTokens);

    // board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());
}

void Controller::on_moveReceived(const Turn &turn)
{
    // qDebug() << "Controller: Move received!";
    game->processOpponentMove(turn);
}

void Controller::on_tokensChanged(const QVector<QString> &newTokens)
{
    // qDebug() << "Controller: Changing Tokens!";
    game->changeTokens(newTokens);
}

void Controller::on_tokenBagReceived(const QVector<QString> &tokenBag)
{
    // qDebug() << "Controller: Update Token Bag!";
    game->setAllTokens(tokenBag);
}

void Controller::setCurrentTokens(const QVector<QString> &newCurrentTokens)
{
    m_currentTokens = newCurrentTokens;
}

void Controller::setCurrentTiles(const QVector<Tile> &newCurrentTiles)
{
    m_currentTiles = newCurrentTiles;
}
