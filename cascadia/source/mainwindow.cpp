#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "setupGame.h"
#include "game.h"
#include "gameGui.h"
#include "scoring.h"
#include "setupPlayers.h"

#include <QDesktopServices>
#include <QPushButton>
#include <QLineEdit>
#include <QDesktopServices>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CascadiaGame) {
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(800, 600);
    backgroundColor = "#b05e27";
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

}

MainWindow::~MainWindow()
{
    delete ui;
    delete board;
    delete settings;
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

    setFixedSize(1600, 800);

    board = new Board(this, backgroundColor);
    board->createBoard();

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

    QObject::connect(btns[0], &QPushButton::clicked, this, &MainWindow::createLobbyWindow);
    QObject::connect(btns[1], &QPushButton::clicked, this, &MainWindow::joinLobbyWindow);
    QObject::connect(btns[2], &QPushButton::clicked, this, &MainWindow::backToMainMenu);
}

void MainWindow::displayRules() {
    QUrl url("https://drive.google.com/file/d/1fY8-__M2f0QSxvBi0P2oycG6F0l1yJiI/view");

    if (!QDesktopServices::openUrl(url)) {
        qDebug() << "Failed to open PDF.";
    }
}

void MainWindow::createLobbyWindow() {
    ui->stackedWidget->setCurrentIndex(3);
    if (ui->stackedWidget->widget(3)->layout())
        delete ui->stackedWidget->widget(3)->layout();

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(7);
    VBLayout->setContentsMargins(0, 0, 0, 0);

    QVector<QPushButton*> btns;
    QStringList buttonLabels = {"Start Game", "Back"};
    for (const QString &label : buttonLabels) {
        QPushButton *button = new QPushButton(label);
        button->setFixedSize(200, 50);
        button->setStyleSheet(buttonStyle);
        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    ui->stackedWidget->widget(3)->setLayout(VBLayout);

    QObject::connect(btns[1], &QPushButton::clicked, this, &MainWindow::backToMainMenu);
}

void MainWindow::joinLobbyWindow() {
    ui->stackedWidget->setCurrentIndex(4);
    if (ui->stackedWidget->widget(4)->layout())
        delete ui->stackedWidget->widget(4)->layout();

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(7);
    VBLayout->setContentsMargins(0, 0, 0, 0);
    VBLayout->setAlignment(Qt::AlignCenter);

    QLabel *ipLabel = new QLabel("Enter Server IP Address:");
    ipLabel->setAlignment(Qt::AlignHCenter);
    ipLabel->setStyleSheet("font-size: 16px; color: white;");
    VBLayout->addWidget(ipLabel, 0, Qt::AlignHCenter);

    QLineEdit *ipInput = new QLineEdit();
    ipInput->setFixedSize(200, 30);
    ipInput->setPlaceholderText("e.g. 192.168.1.1");
    ipInput->setStyleSheet("font-size: 16px;");
    VBLayout->addWidget(ipInput, 0, Qt::AlignHCenter);

    QVector<QPushButton*> btns;
    QStringList buttonLabels = {"Join Game", "Back"};
    for (const QString &label : buttonLabels) {
        QPushButton *button = new QPushButton(label);
        button->setFixedSize(200, 50);
        button->setStyleSheet(buttonStyle);
        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    ui->stackedWidget->widget(4)->setLayout(VBLayout);

    QObject::connect(btns[1], &QPushButton::clicked, this, &MainWindow::backToMainMenu);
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
