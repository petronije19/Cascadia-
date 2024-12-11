#ifndef TILESTORAGE_H
#define TILESTORAGE_H

#include "tile.h"
#include <QVector>
#include <QString>

class TileStorage {
public:
    TileStorage(const QString& jsonFilePath);

    const std::vector<Tile>& allTiles() const;

    const std::vector<std::vector<Tile>>& startingTiles() const;

private:
    void parseTilesFromJson(const QString& jsonFilePath);

    std::vector<Tile> m_allTiles;
    std::vector<std::vector<Tile>> m_startingTiles;
};

#endif // TILESTORAGE_H
