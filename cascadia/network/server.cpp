#include "server.h"

Server::Server(int port, QObject *parent)
    : QObject{parent}
{
    if (port <= 0) {
        qDebug() << "Invalid port value:" << port;
        return;
    }

    server = new QTcpServer(this);
    connect(server, &QTcpServer::newConnection, this, &Server::on_clientConnecting);

    auto _isStarted = server->listen(QHostAddress::Any, port);
    if(!_isStarted) {
        qDebug() << "Server could not start";
    } else {
        qDebug() << "Server started at port:" << port;
        // ako su server i klijent na razlicitim racunarima u istoj lokalnoj mrezi:
        // koristi se IP adresa servera: 192.168.x.x
        printServerAddress();
    }
}

Server::~Server()
{

}

void Server::printServerAddress() {
    const auto addresses = QNetworkInterface::allAddresses();
    for (const QHostAddress &address : addresses) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && !address.isLoopback()) {
            qDebug() << "Server is running on IP:" << address.toString();
        }
    }
}

bool Server::isStarted() const
{
    return this->_isStarted;
}

void Server::on_clientConnecting()
{
    qDebug() << "A client connected to server";
    auto socket = server->nextPendingConnection();

    // connect(socket, &QTcpSocket::disconnected, this, &DemoTCPServer::clientDisconnected);

    socketsList.append(socket);

    emit newClientConnected();
}

void Server::on_clientDisconnected()
{

}
