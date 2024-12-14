#include "clientservice.h"

ClientService::ClientService() : client{nullptr} {}

void ClientService::connectToServer(const QString &hostAddress, int port, const QString &username) {
    if (client == nullptr) {
        client = new Client(hostAddress, port, username);

        connect(client, &Client::clientConnected, this, &ClientService::on_ConnectedToServer);
        connect(client, &Client::clientDisconnected, this, &ClientService::on_DisconnectedFromServer);
        // connect(client, &Client::messageReceived, this, &ClientService::on_MessageReceived);
    }
}

// void ClientService::sendMessageToServer(const QString &message) {

// }

void ClientService::on_ConnectedToServer() {
    emit connectedToServer();
}

void ClientService::on_DisconnectedFromServer() {
    emit disconnectedFromServer();
}

// void ClientService::on_MessageReceived(const QString &message) {
//     emit messageReceived(message);
// }
