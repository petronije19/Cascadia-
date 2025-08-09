#ifndef PLAYERDATA_H
#define PLAYERDATA_H

#include <QString>
#include <QVariant>
#include <QVector>

#include "../source/serializable.h"
#include "../source/tiledata.h"

class PlayerData : public Serializable
{
  public:
    PlayerData();
    PlayerData(int id, const QString &name, const QVector<TileData> &tiles);

    int                      getPlayerId() const;
    const QString           &getPlayerName() const;
    const QVector<TileData> &getCentralTiles() const;

    QVariant toVariant() const override;
    void     fromVariant(const QVariant &variant) override;

  private:
    int               playerId;
    QString           playerName;
    QVector<TileData> centralTiles;
};

#endif // PLAYERDATA_H
