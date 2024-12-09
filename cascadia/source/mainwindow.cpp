#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "setupGame.h"
#include "game.h"
#include "gameGui.h"
#include "hexagongrid.h"

#include <QDesktopServices>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CascadiaGame) {
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(1600, 800);
    backgroundColor = "#b05e27";

    ui->stackedWidget->widget(0)->setStyleSheet(
        QString("QWidget { background-color: %1; }").arg(backgroundColor)
        );

    QVector<QPushButton*> buttons;
    setupMainMenu(ui->stackedWidget->widget(0), buttons);
    connectButtons(buttons);
}


MainWindow::~MainWindow() {
    delete ui;
    delete board;
}

void MainWindow::setupMainMenu(QWidget *currentWidget, QVector<QPushButton*> &buttons) {
    if (currentWidget) {
        QVBoxLayout *VBLayout = new QVBoxLayout();
        VBLayout->setSpacing(7);
        VBLayout->setContentsMargins(0, 0, 0, 0);

        QColor buttonColor(backgroundColor);
        buttonColor = buttonColor.darker(120);
        QString buttonStyle = QString("QPushButton {"
                                      "   background-color: %1;"
                                      "   border: 4px solid #333333;"
                                      "   color: white;"
                                      "   font-size: 16px;"
                                      "   padding: 10px;"
                                      "}"
                                      ).arg(buttonColor.name());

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

void MainWindow::connectButtons(QVector<QPushButton*> buttons) {
    connect(buttons[0], &QPushButton::clicked, this, &MainWindow::singlePlayer);
    connect(buttons[1], &QPushButton::clicked, this, &MainWindow::multiPlayer);
    connect(buttons[2], &QPushButton::clicked, this, &MainWindow::displayRules);
    connect(buttons[3], &QPushButton::clicked, this, &MainWindow::settings);
    connect(buttons[4], &QPushButton::clicked, this, &MainWindow::exitGame);
}

void MainWindow::singlePlayer() {
    ui->stackedWidget->setCurrentIndex(1);
    ui->stackedWidget->widget(1)->setStyleSheet("QWidget {background-color: " + backgroundColor + ";}");
    board = new Board(this, backgroundColor);
    board->createBoard();

    int numOfPlayers = 1;
    std::vector<std::string> playerNames = {"Petar"};
    SetupGame* sg = new SetupGame(numOfPlayers, playerNames);
    Player player(0, "Peter");
    Game* game = new Game(sg->allTiles(), sg->currentTiles(), sg->allTokens(), sg->currentTokens(), board, {player});

    GameGui* gameGui = new GameGui(board);
    gameGui->setGame(game);
    gameGui->setupUi();
}

void MainWindow::multiPlayer() {
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::displayRules() {
    QUrl url("https://drive.google.com/file/d/1fY8-__M2f0QSxvBi0P2oycG6F0l1yJiI/view");

    if (!QDesktopServices::openUrl(url)) {
        qDebug() << "Failed to open PDF.";
    }
}

void MainWindow::settings() {
    ui->stackedWidget->setCurrentIndex(4);
}

void MainWindow::exitGame() {
    close();
}

void MainWindow::backToMainMenu(){
    ui->stackedWidget->setCurrentIndex(0);
}
