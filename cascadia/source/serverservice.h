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

signals:
    void clientConnected();

private slots:
    void on_btnStartGame_clicked();
    void on_newClientConnected();
    void on_clientDisconnected();

private:
    Server *server;
};

#endif // SERVERSERVICE_H
