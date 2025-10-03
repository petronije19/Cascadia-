#ifndef SETUPPLAYERS_H
#define SETUPPLAYERS_H

#include <QString>
#include <QVector>
#include <map>

#include "player.h"
#include "tile.h"

class SetupPlayers {
   public:
    SetupPlayers(QVector<Player*>& players);

    void setupPlayerOrder();

    std::map<int, QVector<Tile>> setupStartingTiles();
    void generateTileData(Player* player, QVector<Tile>& startingTiles);

    QVector<Player*> playerOrder() const;

   private:
    int m_numOfPlayers;
    QVector<Player*> m_playerOrder;
};

#endif  // SETUPPLAYERS_H
