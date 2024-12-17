#include "server.h"
#include <QDebug>

Server::Server(int port, QObject *parent)
    : QObject{parent}
{
    if (port <= 0) {
        qDebug() << "Invalid port value:" << port;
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

    // connect(server, &QTcpServer::newConnection, this, &Server::on_clientConnecting);

    auto _isStarted = server->listen(QHostAddress::Any, port);
    if(!_isStarted) {
        qDebug() << "Server could not start";
    } else {
        qDebug() << "Server started at port:" << port;
        // ako su server i klijent na razlicitim racunarima u istoj lokalnoj mrezi:
        // koristi se IP adresa servera: 192.168.x.x
        printServerAddress();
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

void Server::sendMessageToAllClients(const QString &message, QTcpSocket *senderSocket)
{
    for(QTcpSocket *client : clients) {
        if(client != senderSocket) {
            client->write(message.toUtf8());
        }
    }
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

    emit newClientConnected(username);
}

void Server::on_clientDisconnected()
{
    numClients--;
    qDebug() << "Client diconnected from this server.";
    emit clientDisconnect();

    if(!numClients) {
        clients.clear();
        server->close();
        _isStarted = false;
        qDebug() << "Server stopped.";
    }
}

void Server::on_readyRead()
{
    QTcpSocket *clientSocket = qobject_cast<QTcpSocket *>(sender());
    QString message = QString(clientSocket->readAll());
    emit newMessage(message);
    sendMessageToAllClients(message, clientSocket);
}

void Server::on_stopServer() {

    for (QTcpSocket *client : clients) {

        client->write("disconnect");
        client->flush();

        // radi i bez ovoga, ovako bi se dva puta pozivalo on_clientDisconnected()
        // connect(client, &QTcpSocket::disconnected, this, &Server::on_clientDisconnected);
    }
    emit stopServer();
}
