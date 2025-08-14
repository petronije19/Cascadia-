#include "clientservice.h"

#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

ClientService::ClientService(QObject *parent) : client{nullptr} {}

ClientService::~ClientService()
{
    delete client;
    client = nullptr;
}

void ClientService::connectToServer(const QString &hostAddress, quint16 port,
                                    const QString &username)
{
    if (client == nullptr)
    {
        client = new Client(hostAddress, port, username);

        connect(client, &Client::clientConnected, this, &ClientService::on_connectedToServer);
        connect(client, &Client::clientDisconnected, this,
                &ClientService::on_disconnectedFromServer);
        connect(client, &Client::messageReceived, this, &ClientService::on_messageReceived);
    }
}

void ClientService::sendMessageToServer(const QString &message)
{
    QVariantMap messageData;
    messageData["type"]     = "message";
    messageData["username"] = client->getUsername();
    messageData["content"]  = message;

    QJsonDocument doc        = QJsonDocument::fromVariant(messageData);
    QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    client->sendMessage(jsonString);
}

auto ClientService::getUsername() -> QString
{
    return client->getUsername();
}

auto ClientService::getClient() const -> Client *
{
    return client;
}

void ClientService::on_connectedToServer()
{
    emit connectedToServer();
}

void ClientService::on_disconnectedFromServer()
{
    emit disconnectedFromServer();
    delete client;
    client = nullptr;
}

void ClientService::on_clientDisconnected()
{
    client->on_disconnectClient();
    delete client;
    client = nullptr;
}

void ClientService::sendPlayersReceived()
{
    QVariantMap messageData;
    messageData["type"] = "playersReceived";

    QJsonDocument doc        = QJsonDocument::fromVariant(messageData);
    QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    client->sendMessage(jsonString);
}

void ClientService::sendMove(const Turn &turn)
{
    QVariantMap moveData;
    moveData["type"]    = "move";
    moveData["content"] = turn.toVariant();

    QJsonDocument doc        = QJsonDocument::fromVariant(moveData);
    QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    client->sendMessage(jsonString);
}

void ClientService::sendTokens(const QVector<QString> &newTokens)
{
    QVariantMap map;
    map["type"] = "tokens";

    QVariantList tokenList;
    for (const QString &token : newTokens)
    {
        tokenList.append(token);
    }
    map.insert("content", tokenList);

    QJsonDocument doc        = QJsonDocument::fromVariant(map);
    QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    client->sendMessage(jsonString);
}

void ClientService::sendAllTokens(const QVector<QString> &tokenBag)
{
    QVariantMap map;
    map["type"] = "bag";

    QVariantList tokenList;
    for (const QString &token : tokenBag)
    {
        tokenList.append(token);
    }
    map.insert("content", tokenList);

    QJsonDocument doc        = QJsonDocument::fromVariant(map);
    QString       jsonString = QString::fromUtf8(doc.toJson(QJsonDocument::Compact));

    client->sendMessage(jsonString);
}

void ClientService::on_messageReceived(const QByteArray &data)
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject())
    {
        qWarning() << "ClientService: Invalid JSON received" << data;
        return;
    }

    QVariantMap json = doc.toVariant().toMap();

    if (!json.contains("type"))
    {
        qWarning() << "ClientService: Malformed JSON message:" << data;
        return;
    }

    QString type = json["type"].toString();

    if (json.contains("compressed") && json["compressed"].toBool())
    {
        QByteArray compressedData   = QByteArray::fromBase64(json["data"].toString().toUtf8());
        QByteArray decompressedData = qUncompress(compressedData);

        if (decompressedData.isEmpty())
        {
            qWarning() << "ClientService: Failed to decompress data! Invalid format?";
            return;
        }

        QJsonDocument decompressedDoc = QJsonDocument::fromJson(decompressedData);
        json                          = decompressedDoc.toVariant().toMap();
    }

    if (type == "disconnect")
    {
        client->on_disconnectedFromServer();
    }

    else if (type == "message")
    {
        QString username = json["username"].toString();
        QString content  = json["content"].toString();
        emit    messageReceived(username, content);
    }

    else if (type == "newClient")
    {
        if (!json.contains("content") || json["content"].typeId() != QMetaType::QString)
        {
            qWarning() << "ClientService: Invalid newClient message format:" << data;
            return;
        }
    }

    else if (type == "players")
    {
        QVariantList allPlayersData = json["playerDataList"].toList();

        QVector<PlayerData> playerDataList;
        for (const QVariant &player : allPlayersData)
        {
            PlayerData playerData;
            playerData.fromVariant(player);
            playerDataList.append(playerData);
        }

        emit playersReceived(playerDataList);
    }

    else if (type == "initializedGame")
    {
        QVariantList allTiles  = json["allTiles"].toList();
        QVariantList allTokens = json["allTokens"].toList();

        QVector<Tile> allTilesList;
        for (const QVariant &var : allTiles)
        {
            QVariantMap tileMap = var.toMap();
            Tile        tile;
            tile.fromVariant(tileMap);
            allTilesList.append(tile);
        }
        QVector<QString> allTokensList;
        for (const QVariant &var : allTokens)
        {
            allTokensList.append(var.toString());
        }

        QVariantList currentTiles       = json["currentTiles"].toList();
        QVariantList currentTokensNames = json["currentTokensNames"].toList();
        QVariantList currentTokens      = json["currentTokens"].toList();

        QVector<Tile> currentTilesList;
        for (const QVariant &var : currentTiles)
        {
            if (!var.isValid() ||
                !QMetaType::canConvert(var.metaType(), QMetaType::fromType<QVariantMap>()))
            {
                qWarning() << "ClientService: Invalid Hexagon QVariant";
                continue;
            }
            Tile tile;
            tile.fromVariant(var);
            currentTilesList.append(tile);
        }
        QVector<QString> currentTokensNamesList;
        for (const QVariant &var : currentTokensNames)
        {
            currentTokensNamesList.append(var.toString());
        }
        for (const QVariant &var : currentTokens)
        {
            if (!var.isValid() ||
                !QMetaType::canConvert(var.metaType(), QMetaType::fromType<QVariantMap>()))
            {
                qWarning() << "ClientService: Invalid Token QVariant";
                continue;
            }
        }

        emit gameInitialized(allTilesList, allTokensList, currentTilesList, currentTokensNamesList);
    }

    else if (type == "move")
    {
        QVariantMap contentMap = json["content"].toMap();

        Turn turn;
        turn.fromVariant(contentMap);

        emit moveReceived(turn);
    }

    else if (type == "tokens")
    {
        QVariantList     tokenList = json["content"].toList();
        QVector<QString> tokens;
        for (const auto &i : tokenList)
        {
            tokens.append(i.toString());
        }
        emit tokensChanged(tokens);
    }

    else if (type == "bag")
    {
        QVariantList     tokenList = json["content"].toList();
        QVector<QString> tokens;
        for (const auto &i : tokenList)
        {
            tokens.append(i.toString());
        }
        emit tokenBagReceived(tokens);
    }

    else if (type == "startGame")
    {
        emit startGame();
    }

    else
    {
        qWarning() << "ClientService: Unknown message type received:" << type;
    }
}
