#pragma once
#ifndef LobbyView_H
#define LobbyView_H

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMessageBox>
#include <QMovie>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QWidget>

class LobbyView : public QWidget
{
    Q_OBJECT

   public:
    LobbyView(QWidget* parent = nullptr);
    ~LobbyView();

    void renderHostView();
    void renderConnectToHostView();
    void renderStartGameView();

    void setPort(quint16 port);
    void setIpAddress(const QString& newIpAddress);

   signals:
    void stopServer();
    void connectToServer(const QString& hostAddress,
			 quint16 port,
			 const QString& username);
    void cancelWaiting();
    void messageEntered(const QString& message);
    void usernameChanged(const QString& username);
    void startMultiplayerGame();

   public slots:
    void addClientToList(const QString& username);
    void removeClient();
    void notifyHost();
    void renderClientWaitingView();
    void returnToMainMenu();
    void stopServerRequested();

   private:
    QWidget* parentWidget;
    QListWidget* clientListWidget;
    quint16 port;
    QString m_ipAddress;

    // TODO: premestiti u drugu klasu
    QListWidget* chatBox;
    QLineEdit* messageInput;
    QPushButton* sendButton;
    QPushButton* backButton;
};

#endif	// LobbyView_H
