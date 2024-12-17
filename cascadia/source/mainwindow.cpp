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
                          "   padding: 10px;"
                          "}"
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

    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::notifyHost);
    connect(clientService, &ClientService::connectedToServer, lobbyView, &LobbyView::renderClientWaitingView);
    connect(clientService, &ClientService::messageReceived, lobbyView, &LobbyView::displayMessageToClient);
    connect(clientService, &ClientService::disconnectedFromServer, lobbyView, &LobbyView::returnToMainMenu);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete board;
    delete settings;
}

QString MainWindow::getBackgroundColor() const
{
    return backgroundColor;
}

Ui::CascadiaGame *MainWindow::getUi() const
{
    return ui;
}

void MainWindow::setupMainMenu(QWidget *currentWidget, QVector<QPushButton*>& buttons) {
    if (currentWidget) {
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

    board = new Board(this, backgroundColor);
    board->createBoard(1);

    int numOfPlayers = 1;
    QVector<QString> playerNames;
    std::vector<std::string> playerNames2;
    playerNames.push_back("Petar");
    playerNames2.push_back("Petar");
    SetupGame *sg = new SetupGame(numOfPlayers, playerNames2);
    Player player(0, "Petar");
    SetupPlayers *sp = new SetupPlayers(playerNames);

    Game *game = new Game(sg->currentTiles(), sg->allTiles(), sg->currentTokens(), sg->allTokens(), board, sp->playerOrder());
    GameGui *gameGui = new GameGui(game);
    gameGui->setupUi();
    /*
    HexagonGrid* grid = board->getHexagonGrid();
    QVector<QVector<Hexagon *>> playerTiles =grid->getBoardTiles();
    playerTiles[9][5]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[9][6]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[9][7]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[9][8]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[9][9]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[9][10]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[9][11]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[9][12]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);

    playerTiles[14][5]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[14][6]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    playerTiles[14][7]->setTileData(true, false, "salmon", {"salmon"}, {"desert"}, 0);
    player.setHexagonGrid(grid);
    Scoring* score = new Scoring(player);
    qDebug() << score->playerAnimalScore();
*/
    qDebug()<< "RADIII :-D";
}

void MainWindow::multiPlayer() {
    ui->stackedWidget->setCurrentIndex(2);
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
    serverService->startServer();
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

Settings *MainWindow::getSettings() const
{
    return settings;
}

QString MainWindow::getButtonStyle() const
{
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

void MainWindow::backToMainMenu() {
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(800, 600);
}
