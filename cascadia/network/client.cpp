#include "client.h"
#include <QHostAddress>
#include <QDebug>

Client::Client(QString ipAddress, int port, QString username, QObject* parent)
    : QObject(parent), m_socket(new QTcpSocket(this)), m_username(username) {

    m_socket->connectToHost(QHostAddress(ipAddress), port);

    connect(m_socket, &QTcpSocket::connected, this, &Client::on_connectClient);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::on_disconnectedFromServer);
}

Client::~Client() {
    if (m_socket->isOpen()) {
        m_socket->close();
    }
    delete m_socket;
}

// void Client::sendMessage(const QString &message)
// {

// }

void Client::setUsername(const QString &username) {
    m_username = username;
}

void Client::on_connectClient() {

    if (m_socket->waitForConnected(5000)) {
        qDebug() << "Successfully connected to server!";

        QByteArray usernameData = m_username.toUtf8();
        m_socket->write(usernameData);
        m_socket->flush();

        emit clientConnected();
    } else {
        qDebug() << "Connection failed: " << m_socket->errorString();
    }
}

//kada klijent prekine vezu (iz GUI)
void Client::on_disconnectClient() {
    if (m_socket && m_socket->isOpen()) {
        m_socket->disconnectFromHost();

        if (m_socket->state() != QAbstractSocket::UnconnectedState) {
            m_socket->waitForDisconnected();
        }
        qDebug() << "Client disconnected from server.";

        m_socket->deleteLater();
        m_socket = nullptr;
    }
}

//kada server prekine vezu
void Client::on_disconnectedFromServer() {
    qDebug() << "Disconnected from server!";
    emit clientDisconnected();

    //oslobodi resurse koje server nije kad se zatvorio
    on_disconnectClient();
}

QTcpSocket* Client::getSocket() {
    return m_socket;
}

bool Client::isConnected() const
{
    return m_connected;
}
