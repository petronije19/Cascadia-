#include "mainwindow.h"
#include "./ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CascadiaGame)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(800, 600);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btSinglePlayer_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void MainWindow::on_btMultiPlayer_clicked() {
    ui->stackedWidget->setCurrentIndex(2);}

void MainWindow::on_btRules_clicked(){
    ui->stackedWidget->setCurrentIndex(3);}

void MainWindow::on_btSettings_clicked(){
    ui->stackedWidget->setCurrentIndex(4);
}

void MainWindow::on_btExit_clicked(){
    close();}

void MainWindow::on_pbBackSinglePlayer_clicked(){
    ui->stackedWidget->setCurrentIndex(0);}

void MainWindow::on_pbBackMultiPlayer_clicked(){
    ui->stackedWidget->setCurrentIndex(0);}

void MainWindow::on_pbBackRules_clicked(){
    ui->stackedWidget->setCurrentIndex(0);}

void MainWindow::on_pbBackSettings_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}
