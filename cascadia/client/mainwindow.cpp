#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "setupGame.h"
#include "game.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CascadiaGame)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(1600, 800);
    setCentralWidget(ui->stackedWidget);

    backgroundColor = "#b05e27";
    ui->stackedWidget->setStyleSheet("QStackedWidget {"
                                     "background-color: " + backgroundColor + ";"
                                                         "}");

    setupMainWindow(ui->stackedWidget->widget(0));
}

MainWindow::~MainWindow()
{
    delete ui;
    delete board;
}

void setupMainWindow(QWidget *currentWidget) {
    if (currentWidget) {
        QVBoxLayout *VBLayout = new QVBoxLayout();
        VBLayout->setSpacing(7);
        VBLayout->setContentsMargins(0, 0, 0, 0);
        QStringList buttonLabels = {"Start Game", "Multiplayer", "Rules", "Settings", "Exit"};
        for (const QString &label : buttonLabels) {
            QPushButton *button = new QPushButton(label);
            button->setFixedSize(200, 50);
            VBLayout->addWidget(button, 0, Qt::AlignHCenter);
        }
        currentWidget->setLayout(VBLayout);
    }
}

void MainWindow::on_btSinglePlayer_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
    board = new Board(this, backgroundColor);
    board->createBoard();

    int numOfPlayers = 1;
    std::vector<std::string> playerNames = {"Petar"};
    SetupGame sg(numOfPlayers, playerNames);
    Game game(sg.allTiles(), sg.currentTiles(), sg.allTokens(), sg.currentTokens(), board);

}

void MainWindow::on_btMultiPlayer_clicked() {
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::on_btRules_clicked(){
    ui->stackedWidget->setCurrentIndex(3);
}

void MainWindow::on_btSettings_clicked(){
    ui->stackedWidget->setCurrentIndex(4);
}

void MainWindow::on_btExit_clicked(){
    close();
}

void MainWindow::on_pbBack_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}
