#ifndef PLACEDTILEDATA_H
#define PLACEDTILEDATA_H

#include <QString>
#include <QVector>

class PlacedTileData {
public:
    PlacedTileData(int row, int col);

    int getRow() const;

    int getCol() const;

    bool getPlacedTile() const;
    void setPlacedTile(bool newPlacedTile);

    bool getIsValid() const;
    void setIsValid(bool newIsValid);

private:
    int row;
    int col;
    bool placedTile;
    bool isValid;
    QString placedToken;
    QVector<QString> animals;
    QVector<QString> habitats;
    int rotation;
};

#endif // PLACEDTILEDATA_H
