#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "setupGame.h"
#include "game.h"
#include "lobbyView.h"
#include "gameGui.h"
#include "setupPlayers.h"
#include <QDesktopServices>
#include <QPushButton>
#include <QLineEdit>
#include <QDesktopServices>
#include <QDebug>

#include<QString>
#include<QVector>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CascadiaGame) {
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(800, 600);
    backgroundColor = QString("#b05e27");
    board = nullptr;
    settings = new Settings();

    ui->stackedWidget->setStyleSheet(QString("QWidget { background-color: %1; }").arg(backgroundColor));

    QColor buttonColor(backgroundColor);
    buttonColor = buttonColor.darker(120);
    buttonStyle = QString("QPushButton {"
                          "   background-color: %1;"
                          "   border: 4px solid #333333;"
                          "   color: white;"
                          "   font-size: 16px;"
                          "   font-weight: bold;"
                          "}"
                          "QPushButton:hover { background-color: rgba(255, 255, 255, 30); }"
                          ).arg(buttonColor.name());

    QVector<QPushButton*> mainBtns;
    setupMainMenu(ui->stackedWidget->widget(0), mainBtns);
    connectButtons(mainBtns);

    serverService = new ServerService();
    clientService = new ClientService();
    lobbyView = new LobbyView(this);

    connect(serverService, &ServerService::clientConnected, lobbyView, &LobbyView::addClientToList);
    connect(serverService, &ServerService::clientDisconnected, lobbyView, &LobbyView::removeClient);
    connect(serverService, &ServerService::serverStopped, this, &MainWindow::backToMainMenu);

    connect(lobbyView, &LobbyView::stopServer, serverService, &ServerService::on_stopServerRequested);
    connect(lobbyView, &LobbyView::connectToServer, clientService, &ClientService::connectToServer);
    connect(lobbyView, &LobbyView::cancelWaiting, clientService, &ClientService::on_clientDisconnected);
    connect(lobbyView, &LobbyView::messageEntered, clientService, &ClientService::sendMessageToServer);

    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::notifyHost);
    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::renderClientWaitingView);
    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
    connect(clientService, &ClientService::messageReceived, lobbyView, &LobbyView::displayMessage);
}

MainWindow::~MainWindow() {
    delete ui;
    delete board;
    delete settings;
}

QString MainWindow::getBackgroundColor() const {
    return backgroundColor;
}

Ui::CascadiaGame *MainWindow::getUi() const {
    return ui;
}

void MainWindow::setupMainMenu(QWidget *currentWidget, QVector<QPushButton*>& buttons) {

    if (currentWidget) {

        if (board) {
            delete board;
            board = nullptr;
        }

        QVBoxLayout *VBLayout = new QVBoxLayout();
        VBLayout->setSpacing(7);
        VBLayout->setContentsMargins(0, 0, 0, 0);

        QStringList buttonLabels = {"Start Game", "Multiplayer", "Rules", "Settings", "Exit"};
        for (const QString &label : buttonLabels) {
            QPushButton *button = new QPushButton(label);
            button->setFixedSize(200, 50);
            button->setStyleSheet(buttonStyle);
            VBLayout->addWidget(button, 0, Qt::AlignHCenter);
            buttons.append(button);
        }
        currentWidget->setLayout(VBLayout);
    } else {
        qDebug() << "Main Menu Widget not initialized!";
    }
}

void MainWindow::connectButtons(QVector<QPushButton*>& buttons) {

    connect(buttons[0], &QPushButton::clicked, this, &MainWindow::singlePlayer);
    connect(buttons[1], &QPushButton::clicked, this, &MainWindow::multiPlayer);
    connect(buttons[2], &QPushButton::clicked, this, &MainWindow::displayRules);
    connect(buttons[3], &QPushButton::clicked, this, &MainWindow::settingsWindow);
    connect(buttons[4], &QPushButton::clicked, this, &MainWindow::exitGame);
}

void MainWindow::singlePlayer() {

    ui->stackedWidget->setCurrentIndex(1);

    if (board) {
        delete board;
        board = nullptr;
    }

    QWidget *gameWidget = ui->stackedWidget->widget(1);
    if (gameWidget->layout()) {
        QLayout *layout = gameWidget->layout();
        QLayoutItem *item;
        while ((item = layout->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete layout;
    }

    Player *player = new Player(0, "Petar");
    board = new Board(this, backgroundColor, player);
    board->createBoard(1);

    QVector<QString> playerNames;
    QVector<QString> playerNames2;
    playerNames.push_back("Petar");
    playerNames2.push_back("Petar");
    Player *player2 = new Player(1, "David");
    // playerNames.push_back("David");
    // playerNames2.push_back("David");
    int numOfPlayers = playerNames.length();
    SetupGame *sg = new SetupGame(numOfPlayers, playerNames2);
    SetupPlayers *sp = new SetupPlayers(playerNames);

    Game *game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder());
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();
    board->getCurrentPlayer()->hexagonGrid()->drawGrid(board->getCentralScene());

    QVector<QVector<Hexagon*>> playerTiles = player2->hexagonGrid()->getBoardTiles();
    playerTiles[8][7]->setTileData(11, true, false, "hawk", {"salmon", "hawk", "fox"}, {"forest", "desert"}, 120);
    playerTiles[9][6]->setTileData(4,true, false, "elk", {"salmon"}, {"desert"}, 0);
    playerTiles[9][7]->setTileData(1,true, false, "fox", {"salmon"}, {"desert"}, 60);
    playerTiles[9][8]->setTileData(2, true, false, "bear", {"salmon"}, {"desert"}, 0);
    playerTiles[10][8]->setTileData(3, true, false, "fox", {"salmon"}, {"desert"}, 60);
    playerTiles[9][10]->setTileData(5, true, false, "salmon", {"salmon"}, {"lake"}, 120);
    playerTiles[9][11]->setTileData(6, true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[9][12]->setTileData(7, true, false, "salmon", {"salmon"}, {"forest"}, 300);
    playerTiles[13][9]->setTileData(12, true, false, "elk", {"salmon"}, {"swamp"}, 0);
    playerTiles[10][9]->setTileData(13, true, false, "elk", {"salmon"}, {"forest"}, 0);
    playerTiles[9][9]->setTileData(14, true, false, "elk", {"salmon"}, {"forest", "desert"}, 240);
    playerTiles[11][8]->setTileData(15, true, false, "elk", {"salmon"}, {"desert"}, 0);
    playerTiles[11][7]->setTileData(16, true, false, "elk", {"salmon"}, {"swamp"}, 60);
    playerTiles[12][8]->setTileData(17, true, false, "elk", {"salmon"}, {"desert", "swamp"}, 0);
    playerTiles[13][8]->setTileData(18, true, false, "elk", {"salmon"}, {"swamp"}, 60);
    playerTiles[10][10]->setTileData(19, true, false, "elk", {"salmon"}, {"mountain"}, 120);
    playerTiles[13][10]->setTileData(20, true, false, "elk", {"salmon"}, {"mountain"}, 0);
    playerTiles[8][10]->setTileData(20, true, false, "elk", {"salmon"}, {"swamp"}, 0);
    playerTiles[8][9]->setTileData(20, true, false, "elk", {"salmon"}, {"mountain"}, 0);
}

void MainWindow::multiPlayer() {

    ui->stackedWidget->setCurrentIndex(2);

    if (board) {
        delete board;
        board = nullptr;
    }

    if (ui->stackedWidget->widget(2)->layout())
        delete ui->stackedWidget->widget(2)->layout();

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(7);
    VBLayout->setContentsMargins(0, 0, 0, 0);

    QVector<QPushButton*> btns;
    QStringList buttonLabels = {"Create Lobby", "Join Lobby", "Back"};
    for (const QString &label : buttonLabels) {
        QPushButton *button = new QPushButton(label);
        button->setFixedSize(200, 50);
        button->setStyleSheet(buttonStyle);
        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    ui->stackedWidget->widget(2)->setLayout(VBLayout);

    QObject::connect(btns[0], &QPushButton::clicked, this, &MainWindow::createLobby);
    QObject::connect(btns[1], &QPushButton::clicked, this, &MainWindow::joinLobby);
    QObject::connect(btns[2], &QPushButton::clicked, this, &MainWindow::backToMainMenu);
}

void MainWindow::createLobby() {

    lobbyView->renderHostView();
    //TODO: premestiti u Controller
    currentPort = serverService->startServer();
    qDebug() << "New port: " << currentPort;
}

void MainWindow::joinLobby() {
    lobbyView->renderConnectToHostView();
}

void MainWindow::displayRules() {

    QUrl url("https://drive.google.com/file/d/1fY8-__M2f0QSxvBi0P2oycG6F0l1yJiI/view");

    if (!QDesktopServices::openUrl(url)) {
        qDebug() << "Failed to open PDF.";
    }
}

Settings *MainWindow::getSettings() const {
    return settings;
}

QString MainWindow::getButtonStyle() const {
    return buttonStyle;
}

void MainWindow::settingsWindow() {

    ui->stackedWidget->setCurrentIndex(5);
    if (ui->stackedWidget->widget(5)->layout())
        delete ui->stackedWidget->widget(5)->layout();

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(30);
    VBLayout->setContentsMargins(0, 0, 0, 0);
    VBLayout->setAlignment(Qt::AlignCenter);
    settings->getToggleButton()->setStyleSheet(buttonStyle);
    VBLayout->addWidget(settings->getToggleButton(), 0, Qt::AlignHCenter);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);
    settings->getDecreaseButton()->setStyleSheet(buttonStyle);
    buttonLayout->addWidget(settings->getDecreaseButton(), 0, Qt::AlignHCenter);
    buttonLayout->addWidget(settings->getVolumeLabel(), 0, Qt::AlignHCenter);
    settings->getIncreaseButton()->setStyleSheet(buttonStyle);
    buttonLayout->addWidget(settings->getIncreaseButton(), 0, Qt::AlignHCenter);
    VBLayout->addLayout(buttonLayout);

    QHBoxLayout *bottomLayout = new QHBoxLayout();
    bottomLayout->setContentsMargins(0, 70, 0, 0);
    settings->getBackButton()->setStyleSheet(buttonStyle);
    bottomLayout->addWidget(settings->getBackButton(), 0, Qt::AlignLeft);
    VBLayout->addLayout(bottomLayout);

    ui->stackedWidget->widget(5)->setLayout(VBLayout);
    QObject::connect(settings->getBackButton(), &QPushButton::clicked, this, &MainWindow::backToMainMenu);
    QObject::connect(settings->getToggleButton(), &QPushButton::clicked, settings, &Settings::toggleMusic);
    QObject::connect(settings->getIncreaseButton(), &QPushButton::clicked, settings, &Settings::increaseVolume);
    QObject::connect(settings->getDecreaseButton(), &QPushButton::clicked, settings, &Settings::decreaseVolume);
}

void MainWindow::exitGame() {
    close();
}

quint16 MainWindow::getCurrentPort() const {
    return currentPort;
}

void MainWindow::backToMainMenu() {

    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(800, 600);
}
