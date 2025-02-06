#include "client.h"
#include <QHostAddress>
#include <QDebug>

Client::Client(QString ipAddress, quint16 port, QString username, QObject* parent)
    : QObject(parent), m_socket(new QTcpSocket(this)), m_username(username) {

    connect(m_socket, &QTcpSocket::connected, this, &Client::on_connectClient);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::on_disconnectedFromServer);
    connect(m_socket, &QTcpSocket::readyRead, this, &Client::on_readyRead);

    m_socket->connectToHost(QHostAddress(ipAddress), port);
    qDebug() << "New client connected...";

}

Client::~Client() {
    if (m_socket->isOpen()) {
        m_socket->close();
    }
    delete m_socket;
}

void Client::sendMessage(const QString &message)
{
    if (!m_socket || !m_socket->isOpen()) {
        qDebug() << "Socket is not open. Cannot send message.";
        return;
    }

    QByteArray messageData = message.toUtf8();

    m_socket->write(messageData);
    m_socket->flush();

    qDebug() << "Message sent to server: " << message;
}

void Client::setUsername(const QString &username) {
    m_username = username;
}

void Client::on_connectClient() {

    if (m_socket->waitForConnected(5000)) {
        qDebug() << "Successfully connected to server!";

        QByteArray usernameData = m_username.toUtf8();
        m_socket->write(usernameData);
        m_socket->flush();

        qDebug() << "Username sent to server!";

        emit clientConnected();

    } else {
        qDebug() << "Connection failed: " << m_socket->errorString();
    }
}
void Client::on_readyRead() {

    if (!m_socket) return;

    QByteArray data = m_socket->readAll();

    if (data == "disconnect") {
        on_disconnectedFromServer();
    }
    else {
        // qDebug() << "Message received from server:" << data;
        QString message = QString::fromUtf8(data);
        emit messageReceived(m_username, message);
    }
}

//kada klijent prekine vezu (iz GUI)
void Client::on_disconnectClient() {

    if (m_socket) {

        //sve signal-slot veze koje su rucno definisane
        //ne utice na interne, ugradjene veze sa serverom (preko QTcpSocket-a)
        disconnect(m_socket, nullptr, nullptr, nullptr);

        if (m_socket->isOpen()) {
            m_socket->disconnectFromHost();
            qDebug() << "Client disconnected from server.";

            if (m_socket->state() != QAbstractSocket::UnconnectedState) {
                m_socket->waitForDisconnected();
            }
        }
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

QString Client::getUsername() const {
    return m_username;
}

bool Client::isConnected() const {
    return m_connected;
}
