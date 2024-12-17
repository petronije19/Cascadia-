#include "serverservice.h"
#include <QDebug>

ServerService::ServerService() : server{nullptr} {}

void ServerService::startServer() {

    if (server == nullptr) {
        int port = std::atoi("12345");
        server = new Server(port);

        connect(server, &Server::newClientConnected, this, &ServerService::on_newClientConnected);
        connect(server, &Server::clientDisconnect, this, &ServerService::on_clientDisconnected);
        connect(server, &Server::newMessage, this, &ServerService::on_messageReceived);
    }
}

void ServerService::on_btnStartGame_clicked() {
    //ovde ili u lobiju
}

void ServerService::on_newClientConnected(const QString &username) {

    emit clientConnected(username);
}

void ServerService::on_clientDisconnected() {
    emit clientDisconnected();
}

void ServerService::on_messageReceived(const QString &message)
{
    qDebug() << "Message received from client:" << message;
    emit messageReceived(message);
}

void ServerService::on_stopServerRequested()
{
    server->on_stopServer();
}

void ServerService::on_stopServer()
{
    emit serverStopped();
}
