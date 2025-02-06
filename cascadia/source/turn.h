#ifndef TURN_H
#define TURN_H

#include "serializable.h"
#include "tiledata.h"

class Turn : public Serializable {

public:
    Turn();
    Turn(TileData *tileData, TileData *placedTokenTileData,
        const QString &placedToken, int playerId, TileData *newTile,
        const QString &newToken);
    Turn(const Turn& other);

    QVariant toVariant() const override;
    void fromVariant(const QVariant &variant) override;

    //testiranje
    void print();

    void setPlacedTileData(TileData* newPlacedTileData);
    void setPlacedTokenTileData(TileData* newPlacedTokenTileData);
    void setPlacedToken(QString* newPlacedToken);
    void setPlayerId(int newPlayerId);
    void setNewTile(TileData* newNewTile);
    void setNewToken(QString newNewToken);

    TileData *getPlacedTileData() const;
    TileData *getPlacedTokenTileData() const;
    QString getPlacedToken() const;
    int getPlayerId() const;
    TileData *getNewTile() const;
    QString getNewToken() const;

private:
    TileData *placedTileData;
    TileData *placedTokenTileData;
    QString placedToken;
    int playerId;
    TileData *newTile;
    QString newToken;
};

#endif // TURN_H
