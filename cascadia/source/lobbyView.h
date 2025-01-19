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

    void setPort(quint16 port);

signals:
    void stopServer();
    void connectToServer(const QString &hostAddress, quint16 port, const QString &username);
    void cancelWaiting();
    void messageEntered(const QString &message);
    void usernameChanged(const QString &username);
    void startMultiplayerGame();

public slots:
    void addClientToList(const QString &username);
    void removeClient();
    void notifyHost();
    void renderClientWaitingView();
    void handleMessage(const QString &message);
    void displayMessage(const QString& username, const QString &message);
    void returnToMainMenu();
    void stopServerRequested();

private:
    QWidget *parentWidget;
    QListWidget *clientListWidget;
    quint16 port;

    //TODO: premestiti u drugu klasu
    QListWidget *chatBox;
    QLineEdit *messageInput;
    QPushButton *sendButton;
    QPushButton *backButton;
};

#endif // LobbyView_H
