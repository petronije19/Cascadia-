#ifndef SERVER_H
#define SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

class Server : public QObject {
    Q_OBJECT

public:
    Server();
    ~Server();

signals:
    void newClientConnected();

private slots:
    void on_client_connecting();

private:
    QTcpServer *server;
    QVector<QTcpSocket*> clients; //socketsList
    bool isStarted;

};

#endif // SERVER_H
