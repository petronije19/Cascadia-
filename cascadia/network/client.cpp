#include "client.h"
#include <QHostAddress>
#include <QDebug>

Client::Client(QString ipAddress, QString username, QObject* parent)
    : QObject(parent), m_socket(new QTcpSocket(this)) {

    connect(m_socket, &QTcpSocket::connected, this, &Client::clientConnected);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::disconnectedFromServer);
}

Client::~Client() {
    if (m_socket->isOpen()) {
        m_socket->close();
    }
    delete m_socket;
}

void Client::setUsername(const QString &username) {
    m_username = username;
}

bool Client::connectClient(QString ipAddress, quint16 port) {
    m_socket->connectToHost(QHostAddress(ipAddress), port);

    if (m_socket->waitForConnected(5000)) {
        qDebug() << "Successfully connected to server!";
        emit clientConnected();
        return true;
    } else {
        qDebug() << "Connection failed: " << m_socket->errorString();
        return false;
    }
}

void Client::disconnectClient() {
    if (m_socket->isOpen()) {
        m_socket->disconnectFromHost();
    }
}

void Client::disconnectedFromServer() {
    qDebug() << "Disconnected from server!";
    emit clientDisconnected();
}

QTcpSocket* Client::getSocket() {
    return m_socket;
}
