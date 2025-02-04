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

public slots:
    //void createLobby();
    //izmena 30.01.2025.
    void createLobby(const QString &username);
    void joinLobby();
    void on_usernameChanged(const QString &username);
    void on_startMultiplayerGame();

    void on_gameInitialized();
    void on_boardReceived();
    void on_moveReceived();
    void on_addNewPlayer();

signals:
    void gameInitialized();
    void boardReceived();
    void moveReceived();
    void addNewPlayer(Player* player);

private:
    MainWindow *mainWindow = nullptr;
    LobbyView *lobbyView = nullptr;
    ServerService *serverService = nullptr;
    ClientService *clientService = nullptr;
    quint16 currentPort = 12345;
    QString m_username;
};

#endif // CONTROLLER_H
