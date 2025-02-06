#include "clientservice.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

ClientService::ClientService() : client{nullptr} {}

void ClientService::connectToServer(const QString &hostAddress, quint16 port, const QString &username) {

    qDebug() << "ClientService::connectToServer";
    if (client == nullptr) {
        client = new Client(hostAddress, port, username);

        connect(client, &Client::clientConnected, this, &ClientService::on_connectedToServer);
        connect(client, &Client::clientDisconnected, this, &ClientService::on_disconnectedFromServer);
        connect(client, &Client::messageReceived, this, &ClientService::on_messageReceived);
    }
}

void ClientService::sendMessageToServer(const QString &message) {

    client->sendMessage(message);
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

void ClientService::on_messageReceived(const QString &jsonMessage) {

    // Parsiranje JSON poruke u QVariant
    QJsonDocument doc = QJsonDocument::fromJson(jsonMessage.toUtf8());
    if (!doc.isObject()) {
        qWarning() << "Invalid JSON received:" << jsonMessage;
        return;
    }

    QVariantMap json = doc.toVariant().toMap();
    QString type = json["type"].toString();

    if (type == "message") {
        QString username = json["username"].toString();
        QString content = json["content"].toString();
        emit messageReceived(username, content);
    }

    else if (type == "board") {
        QVariantList hexagonVarList = json["hexagons"].toList();
        QVariantList tokenVarList = json["tokens"].toList();

        QList<Hexagon*> hexagonList;
        for (const QVariant &var : hexagonVarList) {
            Hexagon* hexagon = qvariant_cast<Hexagon*>(var);
            if (hexagon) {
                hexagonList.append(hexagon);
            } else {
                qWarning() << "Failed to convert QVariant to Hexagon*";
            }
        }
        QList<Token*> tokenList;
        for (const QVariant &var : tokenVarList) {
            Token* token = qvariant_cast<Token*>(var);
            if (token) {
                tokenList.append(token);
            } else {
                qWarning() << "Failed to convert QVariant to Token*";
            }
        }
        emit boardReceived(hexagonList, tokenList);
    }

    else if (type == "initializedGame") {
        QVariantList tileVarList = json["tiles"].toList();
        QVariantList tokenVarList = json["tokens"].toList();
        QVariantList playerVarList = json["players"].toList();

        QList<Tile> tileList;
        for (const QVariant &var : tileVarList) {
            Tile tile = var.value<Tile>();
            tileList.append(tile);
        }
        QList<QString> tokenList;
        for (const QVariant &var : tokenVarList) {
            tokenList.append(var.toString());
        }
        QList<Player *> playerList;
        for (const QVariant &var : playerVarList) {
            Player *player = qvariant_cast<Player *>(var);
            if (player) {
                playerList.append(player);
            } else {
                qWarning() << "Failed to convert QVariant to Player*";
            }
        }
        emit gameInitialized(tileList, tokenList, playerList);
    }

    else if (type == "move") {
        TileData *placedTileData = qvariant_cast<TileData*>(json["placedTileData"]);
        TileData *placedTokenTileData = qvariant_cast<TileData*>(json["placedTokenTileData"]);
        QString placedToken = json["placedToken"].toString();
        int playerId = json["playerId"].toInt();
        TileData *newTile = qvariant_cast<TileData*>(json["newTile"]);
        QString newToken = json["newToken"].toString();

        emit moveReceived(placedTileData, placedTokenTileData, placedToken, playerId, newTile, newToken);
    }

    else {
        qWarning() << "Unknown message type received:" << type;
    }
}
