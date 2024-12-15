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
#include <QMovie>

class LobbyView : public QWidget {
    Q_OBJECT

public:
    LobbyView(QWidget *parent = nullptr);
    ~LobbyView();

    void renderHostView();
    void renderConnectToHostView();
    void renderStartGameView();

signals:
    void stopServer();
    void connectToServer(const QString &hostAddress, int, const QString &username);
    void cancelWaiting();

public slots:
    void addClientToList(const QString &username);
    void removeClient();

    void notifyHost();
    void renderClientWaitingView();
    void displayMessageToClient(const QString &message);
    void returnToMainMenu();
    void stopServerRequested();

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
