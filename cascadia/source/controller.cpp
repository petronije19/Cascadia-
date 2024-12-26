#include "controller.h"

Controller::Controller(QObject *parent)
    : QObject(parent) {

    serverService = new ServerService();
    clientService = new ClientService();

    mainWindow = new MainWindow();
    mainWindow->setController(this);
    mainWindow->show();

    lobbyView = new LobbyView(mainWindow);
    lobbyView->setPort(currentPort);

    connect(serverService, &ServerService::clientConnected, lobbyView, &LobbyView::addClientToList);
    connect(serverService, &ServerService::clientDisconnected, lobbyView, &LobbyView::removeClient);
    connect(serverService, &ServerService::serverStopped, mainWindow, &MainWindow::backToMainMenu);

    connect(lobbyView, &LobbyView::stopServer, serverService, &ServerService::on_stopServerRequested);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
    connect(lobbyView, &LobbyView::cancelWaiting, clientService, &ClientService::on_clientDisconnected);
    connect(lobbyView, &LobbyView::messageEntered, clientService, &ClientService::sendMessageToServer);

    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::notifyHost);
    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::renderClientWaitingView);
    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
    connect(clientService, &ClientService::messageReceived, lobbyView, &LobbyView::displayMessage);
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

    lobbyView->renderHostView();
    currentPort = serverService->startServer();
    qDebug() << "New port: " << currentPort;
}

void Controller::joinLobby() {

    lobbyView->renderConnectToHostView();
}
