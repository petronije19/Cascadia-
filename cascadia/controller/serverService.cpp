#include "serverService.h"

#include <QDebug>
#include <QJsonDocument>

ServerService::ServerService(QObject *parent) : server{nullptr} {}

ServerService::~ServerService()
{
    delete server;
}

auto ServerService::startServer() -> quint16
{
    if (server == nullptr)
    {
        server = new Server(12345, 12355);

        connect(server, &Server::newClientConnected, this, &ServerService::on_newClientConnected);
        connect(server, &Server::clientDisconnect, this, &ServerService::on_clientDisconnected);
        connect(server, &Server::newMessage, this, &ServerService::on_messageReceived);
        connect(server, &Server::moveReceived, this, &ServerService::on_moveReceived);
        connect(server, &Server::tokensReceived, this, &ServerService::on_tokensReceived);
        connect(server, &Server::tokenBagReceived, this, &ServerService::on_tokenBagReceived);
        connect(server, &Server::stopServer, this, &ServerService::on_stopServer);
    }

    return server->getCurrentPort();
}

auto ServerService::getUsernames() -> QVector<QString>
{
    return server->getUsernames();
}

auto ServerService::getPlayers() -> QVector<Player *>
{
    return server->getPlayers();
}

void ServerService::startMultiplayerGame()
{
    QVariantMap map;
    map.insert("type", "startGame");
    QJsonDocument jsonDoc    = QJsonDocument::fromVariant(map);
    QString       jsonString = QString::fromUtf8(jsonDoc.toJson(QJsonDocument::Compact));
    server->sendMessageToAllClientsExcept(jsonString, hostSocket);
}

void ServerService::broadcastPlayer(QVector<PlayerData> &playerDataList)
{
    QVariantMap map;
    map.insert("type", "players");

    QVariantList playerList;
    for (const PlayerData &playerData : playerDataList)
    {
        playerList.append(playerData.toVariant());
    }
    map.insert("playerDataList", playerList);

    QJsonDocument jsonDoc    = QJsonDocument::fromVariant(map);
    QString       jsonString = QString::fromUtf8(jsonDoc.toJson(QJsonDocument::Compact));

    server->sendMessageToAllClients(jsonString);
}

void ServerService::broadcastInitializedGame(QVector<Tile> &allTiles, QVector<QString> &allTokens,
                                             QVector<Tile>    &currentTiles,
                                             QVector<QString> &currentTokensNames,
                                             QVector<Token *> &currentTokens)
{
    QVariantMap map;
    map.insert("type", "initializedGame");

    QVariantList allTilesList;
    for (const Tile &tile : allTiles)
    {
        allTilesList.append(tile.toVariant());
    }
    map.insert("allTiles", allTilesList);
    map.insert("allTokens", QVariant::fromValue(allTokens));

    QVariantList currentTilesList;
    for (const Tile &tile : currentTiles)
    {
        currentTilesList.append(tile.toVariant());
    }
    map.insert("currentTiles", currentTilesList);

    map.insert("currentTokensNames", QVariant::fromValue(currentTokensNames));

    QVariantList tokenList;
    for (Token *token : currentTokens)
    {
        tokenList.append(token->toVariant());
    }
    map.insert("currentTokens", tokenList);

    QJsonDocument jsonDoc        = QJsonDocument::fromVariant(map);
    QByteArray    compressedData = qCompress(jsonDoc.toJson(QJsonDocument::Compact));

    QVariantMap compressedMap;
    compressedMap.insert("type", "initializedGame");
    compressedMap.insert("compressed", true);
    compressedMap.insert("data", QString::fromUtf8(compressedData.toBase64()));

    QJsonDocument finalDoc        = QJsonDocument::fromVariant(compressedMap);
    QString       finalJsonString = QString::fromUtf8(finalDoc.toJson(QJsonDocument::Compact));

    server->sendMessageToAllClients(finalJsonString);
}

void ServerService::addNewPlayer(Player *player)
{
    server->addNewPlayer(player);
}

void ServerService::on_newClientConnected(const QString &username)
{
    emit clientConnected(username);
}

void ServerService::on_clientDisconnected()
{
    emit clientDisconnected();
}

void ServerService::on_messageReceived(const QString &type, const QString &content,
                                       const QString &username, QTcpSocket *sender)
{
    if (type == "message")
    {
        QVariantMap messageData;
        messageData["type"]      = "message";
        messageData["username"]  = username;
        messageData["content"]   = content;
        QJsonDocument doc        = QJsonDocument::fromVariant(messageData);
        QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));
        server->sendMessageToAllClientsExcept(jsonString, sender);
    }
    else if (type == "newClient")
    {

    }
    else if (type == "playersReceived")
    {
        receivedPlayers++;
        checkNumOfReceived();
    }
    else
    {
        qDebug() << "ServerService: Unknown message type received:" << type;
    }
}

void ServerService::on_moveReceived(const QString &type, const QVariantMap &contentMap,
                                    QTcpSocket *sender)
{
    QVariantMap messageData;
    messageData["type"]    = "move";
    messageData["content"] = contentMap;

    QJsonDocument doc        = QJsonDocument::fromVariant(messageData);
    QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    server->sendMessageToAllClientsExcept(jsonString, sender);
}

void ServerService::on_tokensReceived(const QString &type, const QVariantList &contentList,
                                      QTcpSocket *sender)
{
    QVariantMap map;
    map["type"]    = "tokens";
    map["content"] = contentList;

    QJsonDocument doc        = QJsonDocument::fromVariant(map);
    QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    server->sendMessageToAllClientsExcept(jsonString, sender);
}

void ServerService::on_tokenBagReceived(const QString &type, const QVariantList &contentList,
                                        QTcpSocket *sender)
{
    QVariantMap map;
    map["type"]    = "bag";
    map["content"] = contentList;

    QJsonDocument doc        = QJsonDocument::fromVariant(map);
    QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    server->sendMessageToAllClientsExcept(jsonString, sender);
}

void ServerService::checkNumOfReceived()
{
    if (receivedPlayers == server->getNumClients() - 1)
    {
        emit allPlayersReceived();
    }
}

auto ServerService::getIpAddress() -> QString
{
    return server->getHostAddress();
}

auto ServerService::getHostSocket() const -> QTcpSocket *
{
    return hostSocket;
}

void ServerService::setHostSocket(QTcpSocket *newHostSocket)
{
    hostSocket = newHostSocket;
}

void ServerService::on_stopServerRequested()
{
    server->on_stopServer();
}

void ServerService::on_stopServer()
{
    delete server;
    server = nullptr;
    emit serverStopped();
}
