#include "clientservice.h"
#include <QDebug>

ClientService::ClientService() : client{nullptr} {}

void ClientService::connectToServer(const QString &hostAddress, quint16 port, const QString &username) {

    qDebug() << "ClientService::connectToServer";
    if (client == nullptr) {
        qDebug() << "client == nullptr";
        client = new Client(hostAddress, port, username);

        connect(client, &Client::clientConnected, this, &ClientService::on_connectedToServer);
        connect(client, &Client::clientDisconnected, this, &ClientService::on_disconnectedFromServer);
        connect(client, &Client::messageReceived, this, &ClientService::on_messageReceived);
    }
}

void ClientService::sendMessageToServer(const QString &message) {

    // TODO: testirati kada se omoguci multiplejer igra
    // client->sendMessage(message);
}

QString ClientService::getUsername() {
    return client->getUsername();
}

void ClientService::on_connectedToServer() {
    emit connectedToServer();
}

void ClientService::on_disconnectedFromServer() {

    emit disconnectedFromServer();
    client = nullptr;
}

void ClientService::on_clientDisconnected() {

    client->on_disconnectClient();
    client = nullptr;
}

void ClientService::on_messageReceived(const QString& username, const QString &message) {

    //TODO: dodati serijalizaciju prosledjene poruke
    // emitovati posebno signal za board a posebno za poruku

    emit messageReceived(username, message);
}
