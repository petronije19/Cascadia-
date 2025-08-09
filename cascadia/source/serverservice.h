#pragma once
#ifndef SERVERSERVICE_H
#define SERVERSERVICE_H

#include <QObject>

#include "../common/playerData.h"
#include "../network/server.h"
#include "hexagon.h"
#include "lobbyView.h"
#include "player.h"
#include "tile.h"
#include "token.h"
#include "turn.h"

class ServerService : public QObject
{
    Q_OBJECT

  public:
    ServerService(QObject *parent = nullptr);
    ~ServerService();
    quint16           startServer();
    QVector<QString>  getUsernames();
    QVector<Player *> getPlayers();
    void              startMultiplayerGame();
    void              broadcastPlayer(QVector<PlayerData> &playerDataList);
    void              broadcastInitializedGame(QVector<Tile> &allTiles, QVector<QString> &allTokens,
                                               QVector<Tile> &currentTiles, QVector<QString> &currentTokensNames,
                                               QVector<Token *> &currentTokens);
    void              addNewPlayer(Player *player);

    void setHostSocket(QTcpSocket *newHostSocket);

    QTcpSocket *getHostSocket() const;
    void        checkNumOfReceived();

    QString getIpAddress();

  signals:
    void clientConnected(const QString &username);
    void clientDisconnected();
    void serverStopped();
    void allPlayersReceived();

  public slots:
    void on_stopServerRequested();
    void on_stopServer();

  private slots:
    void on_newClientConnected(const QString &username);
    void on_clientDisconnected();
    void on_messageReceived(const QString &type, const QString &content, const QString &username,
                            QTcpSocket *sender);
    void on_moveReceived(const QString &type, const QVariantMap &contentMap, QTcpSocket *sender);
    void on_tokensReceived(const QString &type, const QVariantList &contentList,
                           QTcpSocket *sender);
    void on_tokenBagReceived(const QString &type, const QVariantList &contentList,
                             QTcpSocket *sender);

  private:
    Server     *server;
    QTcpSocket *hostSocket;
    int         receivedPlayers = 0;
};

#endif // SERVERSERVICE_H
