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
    void renderStartGameView();

public slots:
    void addClientToList();
    void displayMessage(const QString &message);
    void removeClient();

private:
    QWidget *parentWidget;
    QListWidget *clientListWidget;

    //TODO: premestiti u drugu klasu
    QListWidget *chatBox;
    QLineEdit *messageInput;
    QPushButton *sendButton;
    QPushButton *backButton;
};

#endif // LobbyView_H
