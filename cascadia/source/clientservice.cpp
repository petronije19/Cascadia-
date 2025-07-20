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

Client *ClientService::getClient() const {
    return client;
}

void ClientService::sendPlayer(Player *player) {

    // Konvertujemo Player objekat u QVariantMap koristeci njegov toVariant metod
    QVariantMap playerData = player->toVariant().toMap();

    // Pravimo JSON objekt koji sadrzi podatke o igracu
    QJsonObject json;
    json["type"] = "player";

    // Dodajemo sve kljuceve iz playerData direktno u json objekt
    for (auto it = playerData.begin(); it != playerData.end(); ++it) {
        json[it.key()] = QJsonValue::fromVariant(it.value());
    }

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

void ClientService::sendPlayersReceived() {

    QVariantMap messageData;
    messageData["type"] = "playersReceived";

    // Konvertujemo QVariantMap u JSON
    QJsonDocument doc = QJsonDocument::fromVariant(messageData);
    QString jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    // Saljemo JSON string serveru
    client->sendMessage(jsonString);
}

void ClientService::sendMove(const Turn &turn) {

    // Konvertujemo Turn u QVariantMap koristeći toVariant()
    QVariantMap moveData;
    moveData["type"] = "move";
    moveData["content"] = turn.toVariant();

    // Konverzija u JSON format
    QJsonDocument doc = QJsonDocument::fromVariant(moveData);
    QString jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    // Slanje JSON stringa serveru
    qDebug() << "ClientService: move sent!";
    // qDebug() << jsonString;
    client->sendMessage(jsonString);
}

void ClientService::sendTokens(const QVector<QString> &newTokens) {

    QVariantMap map;
    map["type"] = "tokens";

    QVariantList tokenList;
    for (const QString &token : newTokens) {
        tokenList.append(token);
    }
    map.insert("content", tokenList);

    // Konverzija u JSON format
    QJsonDocument doc = QJsonDocument::fromVariant(map);
    QString jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    // Slanje JSON stringa serveru
    qDebug() << "ClientService: tokens sent!";
    qDebug() << jsonString;
    client->sendMessage(jsonString);
}

void ClientService::sendAllTokens(const QVector<QString> &tokenBag) {

    QVariantMap map;
    map["type"] = "bag";

    QVariantList tokenList;
    for (const QString &token : tokenBag) {
        tokenList.append(token);
    }
    map.insert("content", tokenList);

    QJsonDocument doc = QJsonDocument::fromVariant(map);
    QString jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    qDebug() << "ClientService: bag sent!";
    qDebug() << jsonString;
    client->sendMessage(jsonString);
}

void ClientService::on_messageReceived(const QByteArray &data) {

    // Parsiranje JSON poruke u QVariant
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        qWarning() << "ClientService: Invalid JSON received" << data;
        return;
    }

    QVariantMap json = doc.toVariant().toMap();

    if (!json.contains("type")) {
        qWarning() << "ClientService: Malformed JSON message:" << data;
        return;
    }

    QString type = json["type"].toString();

    qDebug() << "ClientService: Message received: ";
    qDebug() << "[type]: " << type;


    // Ako postoje kompresovani podaci, dekompresujemo ih
    if (json.contains("compressed") && json["compressed"].toBool()) {

        QByteArray compressedData = QByteArray::fromBase64(json["data"].toString().toUtf8());
        QByteArray decompressedData = qUncompress(compressedData);

        if (decompressedData.isEmpty()) {
            qWarning() << "ClientService: Failed to decompress data! Invalid format?";
            return;
        }

        // Pretvaramo dekompresovane podatke nazad u JSON
        QJsonDocument decompressedDoc = QJsonDocument::fromJson(decompressedData);
        json = decompressedDoc.toVariant().toMap();
    }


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
            qWarning() << "ClientService: Invalid newClient message format:" << data;
            return;
        }
        QString username = json["content"].toString();
        qDebug() << "ClientService: New client connected:" << username;
        // emit clientConnected(username);
    }

    else if (type == "players") {

        QVariantList allPlayersData = json["playerDataList"].toList();

        QVector<PlayerData> playerDataList;
        for (const QVariant &player : allPlayersData) {
            PlayerData playerData;
            playerData.fromVariant(player);
            playerDataList.append(playerData);
        }

        emit playersReceived(playerDataList);
    }

    else if (type == "initializedGame") {

        // qDebug() << "initializedGame" << json;

        QVariantList allTiles = json["allTiles"].toList();
        QVariantList allTokens = json["allTokens"].toList();

        QVector<Tile> allTilesList;
        for (const QVariant &var : allTiles) {
            QVariantMap tileMap = var.toMap();
            Tile tile;
            tile.fromVariant(tileMap);
            allTilesList.append(tile);
        }
        QVector<QString> allTokensList;
        for (const QVariant &var : allTokens) {
            allTokensList.append(var.toString());
        }

        QVariantList currentTiles = json["currentTiles"].toList();
        QVariantList currentTokensNames = json["currentTokensNames"].toList();
        QVariantList currentTokens = json["currentTokens"].toList();

        QVector<Tile> currentTilesList;
        for (const QVariant &var : currentTiles) {
            if (!var.isValid() || !var.canConvert(QMetaType::QVariantMap)) {
                qWarning() << "ClientService: Invalid Hexagon QVariant";
                continue;
            }
            Tile tile;
            tile.fromVariant(var);
            currentTilesList.append(tile);
        }
        QVector<QString> currentTokensNamesList;
        for (const QVariant &var : currentTokensNames) {
            currentTokensNamesList.append(var.toString());
        }
        QVector<Token*> currentTokensList;
        for (const QVariant &var : currentTokens) {
            if (!var.isValid() || !var.canConvert(QMetaType::QVariantMap)) {
                qWarning() << "ClientService: Invalid Token QVariant";
                continue;
            }
            //currentTokensList nestaje kad izadjemo iz bloka
            //ali se pokazivaci kopiraju i nastavljaju da zive u drugoj funkciji
            Token* token = new Token();
            token->fromVariant(var);
            currentTokensList.append(token);
        }

        // Odgovornost za dealokaciju sada prelazi na novu funkciju koja je primila listu!!!
        emit gameInitialized(allTilesList, allTokensList, currentTilesList,
                            currentTokensNamesList, currentTokensList);
    }

    else if (type == "move") {

        // qDebug() << "ClientService: Received message of type:" << type;
        QVariantMap contentMap = json["content"].toMap();
        // qDebug() << "ClientService: Content: " << contentMap;

        Turn turn;
        turn.fromVariant(contentMap);

        qDebug() << "ClientService: Turn: ";
        qDebug() << "ClientService: Placed Token: " << turn.getPlacedToken();
        qDebug() << "ClientService: Token Index: " << turn.getSelectedTokenIndex();

        emit moveReceived(turn);
    }

    else if (type == "tokens") {
        qDebug() << "ClientService: Tokens received";
        QVariantList tokenList = json["content"].toList();
        QVector<QString> tokens;
        for (int i = 0; i < tokenList.size(); i++) {
            tokens.append(tokenList[i].toString());
            qDebug() << "   token: " + tokenList[i].toString();
        }
        emit tokensChanged(tokens);
    }

    else if (type == "bag") {
        qDebug() << "ClientService: Token bag received";
        QVariantList tokenList = json["content"].toList();
        QVector<QString> tokens;
        for (int i = 0; i < tokenList.size(); i++) {
            tokens.append(tokenList[i].toString());
            qDebug() << "   token: " + tokenList[i].toString();
        }
        emit tokenBagReceived(tokens);
    }

    else if (type == "startGame") {
        emit startGame();
    }

    else {
        qWarning() << "ClientService: Unknown message type received:" << type;
    }
}
