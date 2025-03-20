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
    void startHostGame();
    void startClientGame();

    void setCurrentTiles(const QVector<Tile> &newCurrentTiles);
    void setCurrentTokens(const QVector<QString> &newCurrentTokens);

signals:
    void playerReceived();

public slots:
    void createLobby(const QString &username);
    void joinLobby();
    void on_usernameChanged(const QString &username);
    void on_startMultiplayerGame();

    void on_playerReceived(int id, const QString& username,
                            QVector<TileData>& centralTilesList);
    void on_gameInitialized(QVector<Tile>& allTiles,
                            QVector<QString>& allTokens,
                            QVector<Tile>& currentTiles,
                            QVector<QString>& currentTokensNames,
                            QVector<Token*> &currentTokens);
    void on_moveReceived(TileData *placedTileData,
                         TileData *placedTokenTileData,
                         QString placedToken,
                         int playerId,
                         TileData *newTile,
                         QString newToken);
    void initialize();

private:
    MainWindow *mainWindow = nullptr;
    LobbyView *lobbyView = nullptr;
    ServerService *serverService = nullptr;
    ClientService *clientService = nullptr;
    quint16 currentPort = 12345;
    QString m_username;
    Player* m_player;
    Game *game;
    Board* board;
    SetupGame *sg;

    QVector<Tile> m_currentTiles;
    QVector<QString> m_currentTokens;
    QVector<Player*> m_playerOrder;

};

#endif // CONTROLLER_H
