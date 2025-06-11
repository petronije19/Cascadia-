#ifndef TURN_H
#define TURN_H

#include "serializable.h"
#include "tiledata.h"

class Turn : public Serializable {

public:
    Turn();
    Turn(TileData *tileData, TileData *placedTokenTileData,
        const QString &placedToken, int playerId, TileData *newTile,
        const QString &newToken, int selectedTileIndex, int selectedTokenIndex,
        bool tokenExchanged, QVector<QString> tokens);
    Turn(const Turn& other);

    QVariant toVariant() const override;
    void fromVariant(const QVariant &variant) override;

    //testiranje
    void print();

    void setPlacedTileData(TileData* newPlacedTileData);
    void setPlacedTokenTileData(TileData* newPlacedTokenTileData);
    void setSelectedTileIndex(int newSelectedTileIndex);
    void setNewTile(TileData* newNewTile);
    void setPlayerId(int newPlayerId);
    void setPlacedToken(QString newPlacedToken);
    void setNewToken(QString newNewToken);
    void setSelectedTokenIndex(int newSelectedTokenIndex);

    TileData *getPlacedTileData() const;
    TileData *getPlacedTokenTileData() const;
    int getSelectedTileIndex() const;
    TileData *getNewTile() const;
    int getPlayerId() const;
    QString getPlacedToken() const;
    QString getNewToken() const;
    int getSelectedTokenIndex() const;

    bool getIfTokenExchanged() const;
    void setIfTokenExchanged(bool newTokenExchanged);

    QVector<QString> getExchangedTokens() const;
    void setExchangedTokens(const QVector<QString>& tokens);

private:
    TileData *placedTileData;
    TileData *placedTokenTileData;
    int selectedTileIndex;
    TileData *newTile;
    int playerId;
    QString placedToken;
    QString newToken;
    int selectedTokenIndex;
    bool isTokenExchanged = false;
    QVector<QString> tokens = QVector<QString>(4);
};

#endif // TURN_H
