#pragma once
#ifndef LOBBY_H
#define LOBBY_H

#include <QWidget>
#include <QMainWindow>
#include <QStackedWidget>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include "../network/server.h"

class Lobby : public QWidget {
    Q_OBJECT

public:
    Lobby(QWidget *parent = nullptr);
    ~Lobby();

    void createLobby();
    void joinLobby();

private slots:
    void on_btnStartGame_clicked();
    void on_newClientConnected();
    void on_clientDisconnected();

private:
    QWidget *parentWidget;
    Server *server;
};

#endif // LOBBY_H
