#ifndef TURN_H
#define TURN_H

#include "serializable.h"
#include "tiledata.h"

class Turn : public Serializable {

public:
    Turn();
    Turn(TileData *tileData, TileData *placedTokenTileData,
        QString &placedToken, int playerId, TileData *newTile,
        QString &newToken);

    QVariant toVariant() const override;
    void fromVariant(const QVariant &variant) override;

    //testiranje
    void print();

    void setPlacedTileData(TileData* newPlacedTileData);
    void setPlacedTokenTileData(TileData* newPlacedTokenTileData);
    void setPlacedToken(const QString* newPlacedToken);
    void setPlayerId(int newPlayerId);
    void setNewTile(TileData* newNewTile);
    void setNewToken(const QString* newNewToken);

private:
    TileData *placedTileData;
    TileData *placedTokenTileData;
    QString placedToken;
    int playerId;
    TileData *newTile;
    QString newToken;
};

#endif // TURN_H
