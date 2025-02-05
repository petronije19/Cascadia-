#pragma once
#ifndef SERVERSERVICE_H
#define SERVERSERVICE_H

#include <QObject>
#include "../network/server.h"
#include "lobbyView.h"
#include "tile.h"
#include "player.h"
#include "hexagon.h"
#include "token.h"
#include "turn.h"

class ServerService : public QObject {
    Q_OBJECT

public:
    ServerService();
    quint16 startServer();
    // TODO: za validaciju, formatiranje poruke ili broadcast
    // void sendMessage(const QString &message);
    QVector<QString> getUsernames();
    QVector<Player*> getPlayers();

    void broadcastBoard(QVector<Hexagon*> &currentHexagons,
                        QVector<Token*> &currentTokens);
    void broadcastInitializedGame(QVector<Tile> &allTiles,
                                  QVector<QString> &allTokens,
                                  QVector<Player*> &playerOrder);
    void broadcastMessage(const QString &message, QTcpSocket *senderSocket);
    void addNewPlayer(Player* player);

signals:
    void clientConnected(const QString &username);
    void clientDisconnected();
    void serverStopped();

public slots:
    void on_stopServerRequested();
    void on_stopServer();

private slots:
    void on_btnStartGame_clicked();
    void on_newClientConnected(const QString &username);
    void on_clientDisconnected();
    void on_messageReceived(const QString &message);

private:
    Server *server;
};

#endif // SERVERSERVICE_H
