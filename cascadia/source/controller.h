#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "./ui_mainwindow.h"
#include "board.h"
#include "clientservice.h"
#include "game.h"
#include "gameGui.h"
#include "lobbyView.h"
#include "mainwindow.h"
#include "serverservice.h"
#include "setupGame.h"
#include "setupPlayers.h"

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

    ServerService *getServerService() const;

    ClientService *getClientService() const;

    void setServerService(ServerService *newServerService);

    void setClientService(ClientService *newClientService);

  signals:
    void playersReceived();

  public slots:
    void createLobby(const QString &username);
    void joinLobby();
    void on_usernameChanged(const QString &username);
    void on_startMultiplayerGame();

    void on_playersReceived(QVector<PlayerData> &playerDataList);
    void on_gameInitialized(QVector<Tile> &allTiles, QVector<QString> &allTokens,
                            QVector<Tile> &currentTiles, QVector<QString> &currentTokensNames);
    void on_moveReceived(const Turn &turn);
    void on_tokensChanged(const QVector<QString> &newTokens);
    void on_tokenBagReceived(const QVector<QString> &newTokens);
    void initialize();

  private:
    MainWindow    *mainWindow    = nullptr;
    LobbyView     *lobbyView     = nullptr;
    ServerService *serverService = nullptr;
    ClientService *clientService = nullptr;
    quint16        currentPort   = 12345;
    QString        m_username;
    Player        *m_player = nullptr;
    Game          *game     = nullptr;
    Board         *board    = nullptr;
    SetupGame     *sg       = nullptr;

    QVector<Tile>     m_currentTiles;
    QVector<QString>  m_currentTokens;
    QVector<Player *> m_playerOrder;
};

#endif // CONTROLLER_H
