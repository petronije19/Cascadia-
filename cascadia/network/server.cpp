#include "server.h"

#include <QDebug>
#include <QJsonDocument>

Server::Server(quint16 startPort, quint16 endPort, QObject *parent) : QObject{parent}
{
    if (startPort <= 0)
    {
        // qDebug() << "Server: Invalid start port value:" << startPort;
        return;
    }
    if (endPort <= 0)
    {
        // qDebug() << "Server: Invalid end port value:" << endPort;
        return;
    }

    server = new QTcpServer(this);

    connect(server, &QTcpServer::newConnection, this,
            [this]()
            {
                QTcpSocket *clientSocket = server->nextPendingConnection();

                connect(clientSocket, &QTcpSocket::readyRead, this,
                        [this, clientSocket]()
                        {
                            QByteArray rawData = clientSocket->readAll();

                            QList<QByteArray> jsonMessages =
                                rawData.split('\n'); // Razdvaja JSON poruke
                            for (const QByteArray &message : jsonMessages)
                            {
                                if (message.trimmed().isEmpty())
                                    continue;

                                QJsonDocument doc = QJsonDocument::fromJson(message);

                                if (!doc.isObject())
                                {
                                    qWarning() << "Server: Invalid JSON received:" << rawData;
                                    return;
                                }

                                QVariantMap json = doc.toVariant().toMap();

                                if (json.contains("type") && json["type"].toString() == "newClient")
                                {
                                    if (!json.contains("content") ||
                                        json["content"].typeId() != QMetaType::QString)
                                    {
                                        qWarning() << "Server: Invalid username format in message:"
                                                   << rawData;
                                        return;
                                    }

                                    QString username = json["content"].toString();
                                    // qDebug() << "Server: New client connected with username:" <<
                                    // username;
                                    on_clientConnecting(username, clientSocket);
                                }
                                else if (json.contains("type") && json["type"].toString() == "move")
                                {
                                    QString type = json["type"].toString();
                                    // qDebug() << "Server: Received message of type:" << type;

                                    QVariantMap contentMap = json["content"].toMap();
                                    // // qDebug() << "Server:content: " << contentMap;

                                    // prosledi ServerService-u za dalju obradu
                                    emit moveReceived(type, contentMap, clientSocket);
                                }
                                else if (json.contains("type") &&
                                         json["type"].toString() == "tokens")
                                {
                                    QString type = json["type"].toString();

                                    QVariantList contentList = json["content"].toList();
                                    // // qDebug() << "Server:content: " << contentList;

                                    emit tokensReceived(type, contentList, clientSocket);
                                }
                                else if (json.contains("type") && json["type"].toString() == "bag")
                                {
                                    QString type = json["type"].toString();

                                    QVariantList contentList = json["content"].toList();
                                    // // qDebug() << "Server:content: " << contentList;

                                    emit tokenBagReceived(type, contentList, clientSocket);
                                }
                                else
                                {
                                    // TODO: content i username proveriti
                                    QString type = json["type"].toString();
                                    QString content =
                                        json["content"]
                                            .toString(); // vratice prazan string ako nema content
                                    // qDebug() << "Server: content: " + content;
                                    QString username = json["username"].toString();

                                    // prosledi ServerService-u za dalju obradu
                                    emit newMessage(type, content, username, clientSocket);
                                }
                            }
                        });
            });

    // Kada se TCP veza zatvori soket moze ostati u TIME_WAIT stanju neko vreme,
    // sto znaci da port nece jos uvek biti dostupan za novu vezu
    for (quint16 port = startPort; port <= endPort; ++port)
    {
        if (server->listen(QHostAddress::Any, port))
        {
            // qDebug() << "Server: Started successfully on port:" << port;
            currentPort = port;
            _isStarted  = true;
            printServerAddress();
            break;
        }
        else
        {
            /* qDebug() << "Server: Failed to start server on port:" << port << "-"
                     << server->errorString();*/
        }
    }
}

Server::~Server()
{
    if (_isStarted)
    {
        emit stopServer();
    }
    // qDebug() << "Server: Server destructor called. Resources have been cleaned
    // up.";
}

void Server::printServerAddress()
{
    const auto addresses = QNetworkInterface::allAddresses();
    for (const QHostAddress &address : addresses)
    {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && !address.isLoopback())
        {
            hostAddress = address.toString();
            // qDebug() << "Server: Server is running on IP:" << hostAddress;
            break;
        }
    }
}

void Server::sendMessageToAllClients(const QString &message)
{
    for (QTcpSocket *client : clients)
    {
        client->write(message.toUtf8() + "\n");
        client->flush();
    }
}

void Server::sendMessageToAllClientsExcept(const QString &message, QTcpSocket *senderSocket)
{
    for (QTcpSocket *client : clients)
    {
        if (client != senderSocket)
        {
            client->write(message.toUtf8() + "\n");
            client->flush();
        }
    }
}

void Server::addNewPlayer(Player *player)
{
    players.append(player);
    // qDebug() << "Server: A player added to server: " <<
    // players.back()->getPlayerId();
}

auto Server::isStarted() const -> bool
{
    return this->_isStarted;
}

void Server::on_clientConnecting(const QString &username, QTcpSocket *clientSocket)
{
    numClients++;

    // qDebug() << "Server: A client connected to server: " << username;

    connect(clientSocket, &QTcpSocket::disconnected, this, &Server::on_clientDisconnected);

    clients.append(clientSocket);
    usernames.append(username);

    emit newClientConnected(username);
}

void Server::on_clientDisconnected()
{
    numClients--;
    // qDebug() << "Server: Client diconnected from this server.";
    emit clientDisconnect();
}

auto Server::getHostAddress() const -> QString
{
    return hostAddress;
}

auto Server::getNumClients() const -> int
{
    return numClients;
}

auto Server::getPlayers() const -> QVector<Player *>
{
    return players;
}

auto Server::getUsernames() const -> QVector<QString>
{
    return usernames;
}

auto Server::getCurrentPort() const -> quint16
{
    return currentPort;
}

void Server::on_stopServer()
{
    for (QTcpSocket *client : clients)
    {
        client->write("disconnect");
        client->flush();
    }
    emit stopServer();

    if (!numClients)
    {
        clients.clear();
        if (server->isListening())
        {
            server->close();
        }
        delete server;
        server     = nullptr;
        _isStarted = false;
        numClients = 0;
        // qDebug() << "Server stopped.";
    }
}
