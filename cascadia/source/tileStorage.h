#ifndef TILESTORAGE_H
#define TILESTORAGE_H

#include "tile.h"
#include <QVector>

#include<QString>
#include<QVector>

class TileStorage {
public:
    TileStorage(const QString& jsonFilePath, const QString& parseType);

    const QVector<Tile>& allTiles() const;

    const QVector<QVector<Tile>>& startingTiles() const;

    void parseAllTilesFromJson(const QString& jsonFilePath);
    void parseStartingTilesFromJson(const QString& jsonFilePath);

private:
    QVector<Tile> m_allTiles;
    QVector<QVector<Tile>> m_startingTiles;
};

#endif // TILESTORAGE_H
