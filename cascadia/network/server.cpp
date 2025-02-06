#include "server.h"
#include <QDebug>

Server::Server(quint16 startPort, quint16 endPort, QObject *parent)
    : QObject{parent}
{
    if (startPort <= 0) {
        qDebug() << "Invalid start port value:" << startPort;
        return;
    }
    if (endPort <= 0) {
        qDebug() << "Invalid end port value:" << endPort;
        return;
    }

    server = new QTcpServer(this);

    connect(server, &QTcpServer::newConnection, this, [this]() {
        QTcpSocket* clientSocket = server->nextPendingConnection();

        connect(clientSocket, &QTcpSocket::readyRead, this, [this, clientSocket]() {
            QByteArray usernameData = clientSocket->readAll();
            QString username = QString::fromUtf8(usernameData);

            qDebug() << "New client connected with username:" << username;

            on_clientConnecting(username, clientSocket);
        });
    });

    // Kada se TCP veza zatvori soket moze ostati u TIME_WAIT stanju neko vreme,
    // sto znaci da port nece jos uvek biti dostupan za novu vezu
    for (quint16 port = startPort; port <= endPort; ++port) {
        if (server->listen(QHostAddress::Any, port)) {
            qDebug() << "Server started successfully on port:" << port;
            currentPort = port;
            _isStarted = true;
            printServerAddress();
            break;
        } else {
            qDebug() << "Failed to start server on port:" << port << "-" << server->errorString();
        }
    }
}

Server::~Server()
{
    if (_isStarted) {
        stopServer();
    }
    qDebug() << "Server destructor called. Resources have been cleaned up.";
}

void Server::printServerAddress() {
    const auto addresses = QNetworkInterface::allAddresses();
    for (const QHostAddress &address : addresses) {
        if (address.protocol() == QAbstractSocket::IPv4Protocol && !address.isLoopback()) {
            qDebug() << "Server is running on IP:" << address.toString();
        }
    }
}

void Server::sendMessageToAllClients(const QString &message) {

    for (QTcpSocket *client : clients) {
        client->write(message.toUtf8());
        client->flush();

    }
}

void Server::sendMessageToAllClientsExcept(const QString &message, QTcpSocket *senderSocket) {
    for(QTcpSocket *client : clients) {
        if(client != senderSocket) {
            client->write(message.toUtf8());
            client->flush();
        }
    }
}

void Server::addNewPlayer(Player *player) {
    players.append(player);
    qDebug() << "A player added to server: " << players.back()->getPlayerId();
}

bool Server::isStarted() const
{
    return this->_isStarted;
}

void Server::on_clientConnecting(const QString& username, QTcpSocket *clientSocket)
{
    numClients++;

    qDebug() << "A client connected to server: " << username;

    connect(clientSocket, &QTcpSocket::disconnected, this, &Server::on_clientDisconnected);
    connect(clientSocket, &QTcpSocket::readyRead, this, &Server::on_readyRead);

    clients.append(clientSocket);
    usernames.append(username);

    emit newClientConnected(username);
}

void Server::on_clientDisconnected()
{
    numClients--;
    qDebug() << "Client diconnected from this server.";
    emit clientDisconnect();
}

void Server::on_readyRead()
{
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket *>(sender());
    QString message = QString(clientSocket->readAll());
    emit newMessage(message);
}

QVector<Player*> Server::getPlayers() const {
    return players;
}

QVector<QString> Server::getUsernames() const {
    return usernames;
}

quint16 Server::getCurrentPort() const
{
    return currentPort;
}

void Server::on_stopServer() {

    for (QTcpSocket *client : clients) {

        client->write("disconnect");
        client->flush();
    }
    emit stopServer();

    if(!numClients) {
        clients.clear();
        if (server->isListening()) {
            server->close();
        }
        delete server;
        server = nullptr;
        _isStarted = false;
        numClients = 0;
        qDebug() << "Server stopped.";
    }
}
