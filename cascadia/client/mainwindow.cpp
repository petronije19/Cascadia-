#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CascadiaGame)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(1600, 800);

    setAttribute(Qt::WA_OpaquePaintEvent);

    backgroundColor = "#b05e27";

    ui->stackedWidget->setStyleSheet("QStackedWidget {"
                                     "background-color: " + backgroundColor + ";"
                                     "}");

    board = new Board(this, backgroundColor);
}

MainWindow::~MainWindow()
{
    delete ui;
    //delete board;
}

void MainWindow::on_btSinglePlayer_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);

    board->createBoard();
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

// void MainWindow::on_pbBackSinglePlayer_clicked(){
//     ui->stackedWidget->setCurrentIndex(0);
// }

void MainWindow::on_pbBackMultiPlayer_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_pbBackRules_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_pbBackSettings_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}
