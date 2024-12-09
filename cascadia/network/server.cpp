#include "server.h"

Server::Server(int port, QObject *parent)
    : QObject{parent}
{
    server = new QTcpServer(this);
    auto _isStarted = server->listen(QHostAddress::Any, port);
    if(!_isStarted) {
        qDebug() << "Server could not start";
    } else {
        qDebug() << "Server started";
    }
}

Server::~Server()
{

}

bool Server::isStarted() const
{
    return this->_isStarted;
}

void Server::on_clientConnecting()
{

}

void Server::on_clientDisconnected()
{

}
