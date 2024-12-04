#ifndef PLACEDTILEDATA_H
#define PLACEDTILEDATA_H

#include <QString>
#include <QVector>

class PlacedTileData {
public:
    PlacedTileData(int row, int col);

private:
    int row;
    int col;
    bool placedTile;
    QString placedToken;
    QVector<QString> animals;
    QVector<QString> habitats;
    int rotation;
};

#endif // PLACEDTILEDATA_H
