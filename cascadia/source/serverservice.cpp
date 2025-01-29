#include "serverservice.h"
#include <QDebug>

ServerService::ServerService() : server{nullptr} {}

quint16 ServerService::startServer() {

    if (server == nullptr) {
        server = new Server(12345, 12355);

        connect(server, &Server::newClientConnected, this, &ServerService::on_newClientConnected);
        connect(server, &Server::clientDisconnect, this, &ServerService::on_clientDisconnected);
        connect(server, &Server::newMessage, this, &ServerService::on_messageReceived);
        connect(server, &Server::stopServer, this, &ServerService::on_stopServer);
    }

    qDebug() << "Server port: " << server->getCurrentPort();
    return server->getCurrentPort();
}

QVector<QString> ServerService::getUsernames() {
    return server->getUsernames();
}

void ServerService::broadcastBoard(QVector<Hexagon *> &currentHexagons, QVector<Token *> &currentTokens) {

}

void ServerService::broadcastInitializedGame(QVector<Tile> &allTiles, QVector<QString> &allTokens, QVector<Player *> &playerOrder) {

}

void ServerService::broadcastMove(const Turn &turn) {

}

void ServerService::on_btnStartGame_clicked() {

}

void ServerService::on_newClientConnected(const QString &username) {
    emit clientConnected(username);
}

void ServerService::on_clientDisconnected() {
    emit clientDisconnected();
}

void ServerService::on_messageReceived(const QString &message) {

    //TODO: dodati serijalizaciju poruka koje treba da se posalju klijentima
    // i deserijalizaciju poruka koje salje kontroler
    // emitovati posebno signal za board a posebno za poruku

    qDebug() << "Message received from client:" << message;
}

void ServerService::on_stopServerRequested() {
    server->on_stopServer();
}

void ServerService::on_stopServer() {

    server = nullptr;
    qDebug() << "Server is nullptr again";
    emit serverStopped();
}
