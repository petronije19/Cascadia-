#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "setupGame.h"
#include "game.h"
#include "lobbyView.h"
#include "gameGui.h"
#include "setupPlayers.h"
#include "board.h"
#include "serverservice.h"
#include "clientservice.h"

class MainWindow;

class Controller : public QObject
{
    Q_OBJECT

public:
    Controller(QObject *parent = nullptr);
    ~Controller();

    void startSinglePlayerGame();
    void startHostGame(Player *player);
    void startClientGame(Player *player);

    void setCurrentTiles(const QVector<Tile> &newCurrentTiles);
    void setCurrentTokens(const QVector<QString> &newCurrentTokens);

public slots:
    void createLobby(const QString &username);
    void joinLobby();
    void on_usernameChanged(const QString &username);
    void on_startMultiplayerGame();

    void on_boardReceived(QVector<Tile>& currentTiles,
                          QVector<QString>& currentTokensNames,
                          QVector<Token*> &currentTokens);
    void on_gameInitialized(QVector<Tile>& allTiles,
                            QVector<QString>& allTokens,
                            QVector<Player*>& playerOrder);
    void on_moveReceived(TileData *placedTileData,
                         TileData *placedTokenTileData,
                         QString placedToken,
                         int playerId,
                         TileData *newTile,
                         QString newToken);

signals:
    void gameInitialized();
    void boardReceived();
    void moveReceived();

private:
    MainWindow *mainWindow = nullptr;
    LobbyView *lobbyView = nullptr;
    ServerService *serverService = nullptr;
    ClientService *clientService = nullptr;
    quint16 currentPort = 12345;
    QString m_username;
    Player *player;
    Game *game;
    Board* board;

    QVector<Tile> m_currentTiles;
    QVector<QString> m_currentTokens;

};

#endif // CONTROLLER_H
