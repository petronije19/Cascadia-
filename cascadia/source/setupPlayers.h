#ifndef SETUPPLAYERS_H
#define SETUPPLAYERS_H

#include "player.h"
#include "tile.h"
#include "tileStorage.h"
#include "hexagongrid.h"
#include <QString>
#include <QVector>
#include <map>

class SetupPlayers{
public:
    SetupPlayers(QVector<QString>& playerNames);

    void setupPlayerOrder(QVector<QString>& playerNames);

    std::map<int, std::vector<Tile>> setupStartingTiles();
    void generateTileData(Player* player, QVector<Tile>& startingTiles);

    QVector<Player*> playerOrder() const;

private:
    int m_numOfPlayers;
    QVector<QString> m_playerNames;
    QVector<Player*> m_playerOrder;
};

#endif // SETUPPLAYERS_H
