#include "clientservice.h"
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

ClientService::ClientService() : client{nullptr} {}

void ClientService::connectToServer(const QString &hostAddress, quint16 port, const QString &username) {

    qDebug() << "ClientService: Connect to server user " << username;

    if (client == nullptr) {
        client = new Client(hostAddress, port, username);

        connect(client, &Client::clientConnected, this, &ClientService::on_connectedToServer);
        connect(client, &Client::clientDisconnected, this, &ClientService::on_disconnectedFromServer);
        connect(client, &Client::messageReceived, this, &ClientService::on_messageReceived);
    }
}

void ClientService::sendMessageToServer(const QString &message) {

    QVariantMap messageData;
    messageData["type"] = "message";
    messageData["username"] = client->getUsername();
    messageData["content"] = message;

    // Konvertujemo QVariantMap u JSON
    QJsonDocument doc = QJsonDocument::fromVariant(messageData);
    QString jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    // Saljemo JSON string serveru
    client->sendMessage(jsonString);
}

QString ClientService::getUsername() {
    return client->getUsername();
}

void ClientService::sendPlayer(Player *player) {

    // Konvertujemo Player objekat u QVariantMap koristeci njegov toVariant metod
    QVariantMap playerData = player->toVariant().toMap();

    // Pravimo JSON objekt koji sadrzi podatke o igracu
    QJsonObject json;
    json["type"] = "player";
    json["content"] = QJsonObject::fromVariantMap(playerData);

    // Pretvaramo JSON objekt u string i saljemo ga serveru
    QJsonDocument doc(json);
    QString jsonString = doc.toJson(QJsonDocument::Compact);

    client->sendMessage(jsonString);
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

void ClientService::sendMove(const Turn &turn) {

    // Konvertovanje podataka iz Turn u QVariantMap
    QVariantMap moveData;
    moveData["type"] = "move";
    moveData["placedTileData"] = QVariant::fromValue(turn.getPlacedTileData());
    moveData["placedTokenTileData"] = QVariant::fromValue(turn.getPlacedTokenTileData());
    moveData["placedToken"] = turn.getPlacedToken();
    moveData["playerId"] = turn.getPlayerId();
    moveData["newTile"] = QVariant::fromValue(turn.getNewTile());
    moveData["newToken"] = turn.getNewToken();

    // Konverzija u JSON format
    QJsonDocument doc = QJsonDocument::fromVariant(moveData);
    QString jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    // Slanje JSON stringa serveru
    client->sendMessage(jsonString);
}

void ClientService::on_messageReceived(const QByteArray &data) {

    // Parsiranje JSON poruke u QVariant
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        // Ne valja JSON format???
        qWarning() << "ClientService: Invalid JSON received";
        return;
    }

    QVariantMap json = doc.toVariant().toMap();

    if (!json.contains("type") || !json.contains("content")) {
        qWarning() << "ClientService: Malformed JSON message:" << data;
        return;
    }

    QString type = json["type"].toString();
    QString content = json["content"].toString();

    qDebug() << "ClientService: Message received: ";
    qDebug() << "---->[type]: " << type;
    qDebug() << "---->[content]: " << content;

    if (type == "disconnect") {
        client->on_disconnectedFromServer();
    }

    else if (type == "message") {
        QString username = json["username"].toString();
        QString content = json["content"].toString();
        emit messageReceived(username, content);
    }

    else if (type == "newClient") {
        if (!json.contains("content") || json["content"].type() != QVariant::String) {
            qWarning() << "Invalid newClient message format:" << data;
            return;
        }
        QString username = json["content"].toString();
        qDebug() << "New client connected:" << username;
        // emit clientConnected(username);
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
        qWarning() << "ClientService: Unknown message type received:" << type;
    }
}
