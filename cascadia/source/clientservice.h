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
#include "../common/playerData.h"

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
    void playersReceived(QVector<PlayerData>& playerDataList);
    void gameInitialized(QVector<Tile>& allTiles,
                         QVector<QString>& allTokens,
                         QVector<Tile>& currentTiles,
                         QVector<QString>& currentTokensNames,
                         QVector<Token*> &currentTokens);
    void moveReceived(const Turn& turn);
    void tokensChanged(const QVector<QString> &newTokens);
    void tokenBagReceived(const QVector<QString> &newTokens);

public slots:
    void on_disconnectedFromServer();
    void on_clientDisconnected();
    void sendPlayersReceived();
    void sendMove(const Turn &turn);
    void sendTokens(const QVector<QString> &newTokens);
    void sendAllTokens(const QVector<QString> &newTokens);

private slots:
    void on_connectedToServer();
    void on_messageReceived(const QByteArray &data);

private:
    Client *client;
};

#endif // CLIENTSERVICE_H
