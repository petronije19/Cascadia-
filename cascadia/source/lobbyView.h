#pragma once
#ifndef LobbyView_H
#define LobbyView_H

#include <QWidget>
#include <QMainWindow>
#include <QStackedWidget>
#include <QMessageBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>

class LobbyView : public QWidget {
    Q_OBJECT

public:
    LobbyView(QWidget *parent = nullptr);
    ~LobbyView();

    void renderHostView();
    void renderConnectToHostView();

public slots:
    void addClientToList();

private:
    QWidget *parentWidget;
    QListWidget *clientListWidget;
};

#endif // LobbyView_H
