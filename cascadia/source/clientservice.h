#pragma once
#ifndef CLIENTSERVICE_H
#define CLIENTSERVICE_H

#include <QObject>
#include "../network/client.h"
#include "hexagon.h"
#include "token.h"
#include "tile.h"
#include "player.h"
#include "turn.h"

class ClientService : public QObject {
    Q_OBJECT

public:
    ClientService();
    void connectToServer(const QString &hostAddress, quint16 port, const QString &username);
    void sendMessageToServer(const QString &message);
    QString getUsername();
    Client *getClient() const;
    void sendPlayer(Player* player);

signals:
    void connectedToServer();
    void disconnectedFromServer();

    void startGame();
    void messageReceived(const QString& username, const QString &message);
    void playerReceived(int id, const QString& username,
                         QVector<TileData>& centralTilesList);
    void gameInitialized(QVector<Tile>& allTiles,
                         QVector<QString>& allTokens,
                         QVector<Tile>& currentTiles,
                         QVector<QString>& currentTokensNames,
                         QVector<Token*> &currentTokens);
    void moveReceived(TileData *placedTileData,
                      TileData *placedTokenTileData,
                      QString placedToken,
                      int playerId,
                      TileData *newTile,
                      QString newToken);

public slots:
    void on_disconnectedFromServer();
    void on_clientDisconnected();
    void sendPlayerReceived();
    void sendMove(const Turn &turn);

private slots:
    void on_connectedToServer();
    void on_messageReceived(const QByteArray &data);

private:
    Client *client;
};

#endif // CLIENTSERVICE_H
