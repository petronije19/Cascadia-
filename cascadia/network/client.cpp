#include "client.h"

#include <QDebug>
#include <QHostAddress>
#include <QJsonDocument>
#include <QVariantMap>
#include <utility>

Client::Client(QString ipAddress, quint16 port, QString username, QObject *parent)
    : QObject(parent), m_socket(new QTcpSocket(this)), m_username(std::move(username))
{
    connect(m_socket, &QTcpSocket::connected, this, &Client::on_connectClient);
    connect(m_socket, &QTcpSocket::disconnected, this, &Client::on_disconnectedFromServer);
    connect(m_socket, &QTcpSocket::readyRead, this, &Client::on_readyRead);

    m_socket->connectToHost(QHostAddress(ipAddress), port);
    // qDebug() << "Client: New client connected...";
}

Client::~Client()
{
    if (m_socket->isOpen())
    {
        m_socket->close();
    }
    delete m_socket;
}

void Client::sendMessage(const QString &jsonString)
{
    if (!m_socket || !m_socket->isOpen())
    {
        // qDebug() << "Client: Socket is not open. Cannot send message.";
        return;
    }

    QByteArray messageData = jsonString.toUtf8();

    m_socket->write(messageData + "\n");
    m_socket->flush();

    // // qDebug() << "Client: JSON message sent to server: " << jsonString;
}

void Client::setUsername(const QString &username)
{
    m_username = username;
}

void Client::on_connectClient()
{
    if (m_socket->waitForConnected(5000))
    {
        // qDebug() << "Client: Successfully connected to server!";

        // Serijalizacija username-a pre nego sto se prosledi
        QVariantMap map;
        map.insert("type", "newClient");
        map.insert("content", m_username);
        QJsonDocument jsonDoc    = QJsonDocument::fromVariant(map);
        QString       jsonString = QString::fromUtf8(jsonDoc.toJson(QJsonDocument::Compact));

        sendMessage(jsonString);
        // qDebug() << "Client: Username sent to server!";
        emit clientConnected();
    }
    else
    {
        // qDebug() << "Client: Connection failed: " << m_socket->errorString();
    }
}
void Client::on_readyRead()
{
    if (!m_socket)
        return;

    m_buffer.append(m_socket->readAll());

    while (true)
    {
        int index = m_buffer.indexOf("\n");
        if (index == -1)
            break;

        QByteArray messageData = m_buffer.left(index);
        m_buffer.remove(0, index + 1);
        // qDebug() << "Client: Sent QByteArray to ClientService";
        emit messageReceived(messageData);
    }
}

// kada klijent prekine vezu (iz GUI)
void Client::on_disconnectClient()
{
    if (m_socket)
    {
        // sve signal-slot veze koje su rucno definisane
        // ne utice na interne, ugradjene veze sa serverom (preko QTcpSocket-a)
        disconnect(m_socket, nullptr, this, nullptr);

        if (m_socket->isOpen())
        {
            m_socket->disconnectFromHost();
            // qDebug() << "Client: Disconnected from server.";

            if (m_socket->state() != QAbstractSocket::UnconnectedState)
            {
                m_socket->waitForDisconnected();
            }
        }
        m_socket->deleteLater();
        m_socket = nullptr;
    }
}

// kada server prekine vezu
void Client::on_disconnectedFromServer()
{
    // qDebug() << "Client: Disconnected from server!";
    emit clientDisconnected();

    // oslobodi resurse koje server nije kad se zatvorio
    on_disconnectClient();
}

auto Client::getSocket() -> QTcpSocket *
{
    return m_socket;
}

auto Client::getUsername() const -> QString
{
    return m_username;
}

auto Client::isConnected() const -> bool
{
    return m_connected;
}
