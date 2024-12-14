#pragma once
#ifndef CLIENTSERVICE_H
#define CLIENTSERVICE_H

#include <QObject>
#include "../network/client.h"

class ClientService : public QObject {
    Q_OBJECT

public:
    ClientService();
    void connectToServer(const QString &hostAddress, int port, const QString &username);
    // void sendMessageToServer(const QString &message);

signals:
    void connectedToServer();
    void disconnectedFromServer();
    void messageReceived(const QString &message);

private slots:
    void on_ConnectedToServer();
    void on_DisconnectedFromServer();
    // void on_MessageReceived(const QString &message);

private:
    Client *client;
};

#endif // CLIENTSERVICE_H
