#pragma once
#ifndef CLIENTSERVICE_H
#define CLIENTSERVICE_H

#include <QObject>
#include "../network/client.h"

class ClientService : public QObject {
    Q_OBJECT

public:
    ClientService();
    void connectToServer(const QString &hostAddress, quint16 port, const QString &username);
    void sendMessageToServer(const QString &message);
    QString getUsername();

signals:
    void connectedToServer();
    void disconnectedFromServer();
    void messageReceived(const QString& username, const QString &message);
    void addNewPlayer();

    void gameInitialized();
    void boardReceived();
    void moveReceived();

public slots:
    void on_disconnectedFromServer();
    void on_clientDisconnected();

private slots:
    void on_connectedToServer();
    void on_messageReceived(const QString& username, const QString &message);

private:
    Client *client;
};

#endif // CLIENTSERVICE_H
