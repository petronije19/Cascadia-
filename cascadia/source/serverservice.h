#pragma once
#ifndef SERVERSERVICE_H
#define SERVERSERVICE_H

#include <QObject>
#include "../network/server.h"

class ServerService : public QObject {
    Q_OBJECT

public:
    ServerService();
    void startServer();
    // TODO: za validaciju, formatiranje poruke ili broadcast
    // void sendMessage(const QString &message);

signals:
    void clientConnected();
    void messageReceived(const QString &message);
    void clientDisconnected();

private slots:
    void on_btnStartGame_clicked();
    void on_newClientConnected();
    void on_clientDisconnected();
    void on_messageReceived(const QString &message);

private:
    Server *server;
};

#endif // SERVERSERVICE_H
