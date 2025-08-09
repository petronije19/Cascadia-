#pragma once
#ifndef SERVER_H
#define SERVER_H

#include <QNetworkInterface>
#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

#include "../source/player.h"

class Server : public QObject
{
    Q_OBJECT

  public:
    Server(quint16 startPort, quint16 endPort, QObject *parent = nullptr);
    ~Server();
    bool isStarted() const;
    void printServerAddress();
    void sendMessageToAllClients(const QString &message);
    void sendMessageToAllClientsExcept(const QString &message, QTcpSocket *senderSocket);
    void addNewPlayer(Player *player);

    quint16           getCurrentPort() const;
    QVector<QString>  getUsernames() const;
    QVector<Player *> getPlayers() const;
    int               getNumClients() const;
    QString           getHostAddress() const;

  signals:
    void newClientConnected(const QString &username);
    void clientDisconnect();
    void newMessage(const QString &type, const QString &content, const QString &username,
                    QTcpSocket *sender);
    void moveReceived(const QString &type, const QVariantMap &, QTcpSocket *sender);
    void tokensReceived(const QString &type, const QVariantList &, QTcpSocket *sender);
    void tokenBagReceived(const QString &type, const QVariantList &, QTcpSocket *sender);
    void stopServer();

  public slots:
    void on_stopServer();

  private slots:
    void on_clientConnecting(const QString &username, QTcpSocket *clientSocket);
    void on_clientDisconnected();

  private:
    QTcpServer           *server;
    QVector<QTcpSocket *> clients;
    QVector<QString>      usernames; // TODO: azurirati
    QVector<Player *>     players;
    bool                  _isStarted;
    int                   numClients  = 0;
    quint16               currentPort = 0;
    QString               hostAddress;
};

#endif // SERVER_H
