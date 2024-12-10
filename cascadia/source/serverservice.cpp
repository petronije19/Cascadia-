#include "serverservice.h"

ServerService::ServerService() {
    server = nullptr;
}

void ServerService::startServer() {

    if (server == nullptr) {
        int port = std::atoi("12345");
        server = new Server(port);

        connect(server, &Server::newClientConnected, this, &ServerService::on_newClientConnected);
        connect(server, &Server::clientDisconnect, this, &ServerService::on_clientDisconnected);
    }
}

void ServerService::on_btnStartGame_clicked() {
    //ovde ili u lobiju
}

void ServerService::on_newClientConnected() {

    emit clientConnected();
}

void ServerService::on_clientDisconnected() {

}
