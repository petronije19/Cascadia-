#ifndef TURN_H
#define TURN_H

#include "serializable.h"
#include "tiledata.h"

class Turn : public Serializable {

public:
    Turn(const TileData &tileData, const TileData &placedTokenTileData,
        const QString &placedToken, int playerId, const TileData &newTile,
        const QString &newToken);

    QVariant toVariant() const override;
    void fromVariant(const QVariant &variant) override;

    //testiranje
    void print();

    void setPlacedTileData(const TileData* newPlacedTileData);
    void setPlacedTokenTileData(const TileData* newPlacedTokenTileData);
    void setPlacedToken(const QString* newPlacedToken);
    void setPlayerId(int newPlayerId);
    void setNewTile(const TileData* newNewTile);
    void setNewToken(const QString* newNewToken);

private:
    TileData placedTileData;
    TileData placedTokenTileData;
    QString placedToken;
    int playerId;
    TileData newTile;
    QString newToken;
};

#endif // TURN_H
