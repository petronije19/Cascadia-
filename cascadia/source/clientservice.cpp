#include "clientservice.h"

ClientService::ClientService() : client{nullptr} {}

void ClientService::connectToServer(const QString &hostAddress, int port, const QString &username) {
    if (client == nullptr) {
        client = new Client(hostAddress, port, username);

        connect(client, &Client::clientConnected, this, &ClientService::on_connectedToServer);
        // connect(client, &Client::clientDisconnected, this, &ClientService::on_disconnectedFromServer);
        // connect(client, &Client::messageReceived, this, &ClientService::on_messageReceived);

        connect(this, &ClientService::disconnectedFromServer, client, &Client::on_disconnectClient);
    }
}

// void ClientService::sendMessageToServer(const QString &message) {

// }

void ClientService::on_connectedToServer() {
    emit connectedToServer();
}

void ClientService::on_disconnectedFromServer() {
    emit disconnectedFromServer();
}

// void ClientService::on_messageReceived(const QString &message) {
//     emit messageReceived(message);
// }
