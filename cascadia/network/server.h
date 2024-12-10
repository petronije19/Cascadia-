#pragma once
#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QNetworkInterface>

class Server : public QObject {
    Q_OBJECT

public:
    Server(int port, QObject *parent = nullptr);
    ~Server();
    bool isStarted() const;
    void printServerAddress();

signals:
    void newClientConnected();
    void clientDisconnect();

private slots:
    void on_clientConnecting();
    void on_clientDisconnected();

private:
    QTcpServer *server;
    QVector<QTcpSocket*> socketsList; //clients
    bool _isStarted;
};

#endif // SERVER_H
