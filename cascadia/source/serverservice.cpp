#include "serverservice.h"
#include <QDebug>
#include <QJsonDocument>

ServerService::ServerService() : server{nullptr} {}

//generisanje JSON poruka za broadcast klijentima

quint16 ServerService::startServer() {

    if (server == nullptr) {
        server = new Server(12345, 12355);

        connect(server, &Server::newClientConnected, this, &ServerService::on_newClientConnected);
        connect(server, &Server::clientDisconnect, this, &ServerService::on_clientDisconnected);
        connect(server, &Server::newMessage, this, &ServerService::on_messageReceived);
        connect(server, &Server::stopServer, this, &ServerService::on_stopServer);
    }

    qDebug() << "ServerService: Server port: " << server->getCurrentPort();
    return server->getCurrentPort();
}

QVector<QString> ServerService::getUsernames() {
    return server->getUsernames();
}

QVector<Player*> ServerService::getPlayers() {
    return server->getPlayers();
}

void ServerService::startMultiplayerGame() {

    QVariantMap map;
    map.insert("type", "startGame");
    QJsonDocument jsonDoc = QJsonDocument::fromVariant(map);
    QString jsonString = QString::fromUtf8(jsonDoc.toJson(QJsonDocument::Compact));
    server->sendMessageToAllClientsExcept(jsonString, hostSocket);
}

void ServerService::broadcastPlayer(int id, const QString& username, QVector<TileData>& centralTiles) {

    QVariantMap map;
    map.insert("type", "players");

    map.insert("id", id);
    map.insert("username", username);

    QVariantList centralTilesList;
    for (const TileData &tileData : centralTiles) {
        centralTilesList.append(tileData.toVariant());
    }
    map.insert("centralTiles", centralTilesList);

    QJsonDocument jsonDoc = QJsonDocument::fromVariant(map);
    QString jsonString = QString::fromUtf8(jsonDoc.toJson(QJsonDocument::Compact));

    server->sendMessageToAllClients(jsonString);
}

void ServerService::broadcastInitializedGame(QVector<Tile>& allTiles,
                                             QVector<QString>& allTokens,
                                             QVector<Tile>& currentTiles,
                                             QVector<QString>& currentTokensNames,
                                             QVector<Token*>& currentTokens) {
    QVariantMap map;
    map.insert("type", "initializedGame");

    QVariantList allTilesList;
    qDebug() << "allTiles size:" << allTiles.size();
    for (const Tile &tile : allTiles) {
        allTilesList.append(tile.toVariant());
    }
    map.insert("allTiles", allTilesList);
    map.insert("allTokens", QVariant::fromValue(allTokens));


    QVariantList currentTilesList;
    for (const Tile &tile : currentTiles) {
        currentTilesList.append(tile.toVariant());
    }
    map.insert("currentTiles", currentTilesList);

    map.insert("currentTokensNames", QVariant::fromValue(currentTokensNames));

    QVariantList tokenList;
    for (Token *token : currentTokens) {
        tokenList.append(token->toVariant());
    }
    map.insert("currentTokens", tokenList);


    // Kompresujemo samo JSON podatke
    QJsonDocument jsonDoc = QJsonDocument::fromVariant(map);
    QByteArray compressedData = qCompress(jsonDoc.toJson(QJsonDocument::Compact));

    // Pravimo novi JSON koji sadrži "type" i kompresovane podatke
    QVariantMap compressedMap;
    compressedMap.insert("type", "initializedGame");
    compressedMap.insert("compressed", true);
    compressedMap.insert("data", QString::fromUtf8(compressedData.toBase64()));

    // Finalni JSON koji server salje
    QJsonDocument finalDoc = QJsonDocument::fromVariant(compressedMap);
    QString finalJsonString = QString::fromUtf8(finalDoc.toJson(QJsonDocument::Compact));

    qDebug() << "server->sendMessageToAllClients(finalJsonString)";
    server->sendMessageToAllClients(finalJsonString);
}

void ServerService::addNewPlayer(Player *player) {
    server->addNewPlayer(player);
}

void ServerService::on_newClientConnected(const QString &username) {

    // Deserijalizacija username-a je zavrsena u Server
    qDebug() << "ServerService: New client connected with username:" << username;

    emit clientConnected(username);
}

void ServerService::on_clientDisconnected() {
    emit clientDisconnected();
}

void ServerService::on_messageReceived(const QString& type, const QString& content, const QString& username, QTcpSocket* sender) {

    if (type == "message") {
        qDebug() << "ServerService: Chat message received:" << content;
        QVariantMap messageData;
        messageData["type"] = "message";
        messageData["username"] = username;
        messageData["content"] = content;
        QJsonDocument doc = QJsonDocument::fromVariant(messageData);
        QString jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));
        server->sendMessageToAllClientsExcept(jsonString, sender);
    }
    else if (type == "newClient") {
        qDebug() << "ServerService: New client connected:" << content;
    }
    else if (type == "playerReceived") {
        qDebug() << "ServerService: A client received player.";
        receivedPlayers++;
        checkNumOfReceived();
    }
    else if (type == "move" || type == "initializedGame") {
        qDebug() << "ServerService: Broadcasting message of type:" << type;
        server->sendMessageToAllClientsExcept(content, sender);
    }
    else {
        qDebug() << "ServerService: Unknown message type received:" << type;
    }
}

void ServerService::checkNumOfReceived() {
    if(receivedPlayers == server->getNumClients()) {
        qDebug() << "allPlayersReceived emitted";
        emit allPlayersReceived();
    }
}

QTcpSocket *ServerService::getHostSocket() const {
    return hostSocket;
}

void ServerService::setHostSocket(QTcpSocket *newHostSocket) {
    hostSocket = newHostSocket;
}

void ServerService::on_stopServerRequested() {
    server->on_stopServer();
}

void ServerService::on_stopServer() {

    server = nullptr;
    qDebug() << "ServerService: Server is nullptr again";
    emit serverStopped();
}
