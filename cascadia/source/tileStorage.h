#ifndef TILESTORAGE_H
#define TILESTORAGE_H

#include "tile.h"
#include <QVector>
#include <QString>

class TileStorage {
public:
    TileStorage(const QString& jsonFilePath, const QString& parseType);

    const std::vector<Tile>& allTiles() const;

    const std::vector<std::vector<Tile>>& startingTiles() const;

    void parseAllTilesFromJson(const QString& jsonFilePath);
    void parseStartingTilesFromJson(const QString& jsonFilePath);

private:
    std::vector<Tile> m_allTiles;
    std::vector<std::vector<Tile>> m_startingTiles;
};

#endif // TILESTORAGE_H
