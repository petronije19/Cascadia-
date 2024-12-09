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

class Lobby : public QWidget {
    Q_OBJECT

public:
    Lobby(QWidget *parent = nullptr);
    ~Lobby();

    void createLobby();
    void joinLobby();


private:
    QWidget *parentWidget;
    QString buttonStyle;
};

#endif // LOBBY_H
