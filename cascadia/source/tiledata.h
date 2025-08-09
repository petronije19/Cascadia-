#ifndef TILEDATA_H
#define TILEDATA_H

#include <QString>
#include <QVector>

#include "serializable.h"

class TileData : public Serializable
{
  public:
    TileData();
    TileData(int row, int col);
    ~TileData();

    int getRow() const;

    int getCol() const;

    bool getPlacedTile() const;
    void setPlacedTile(bool newPlacedTile);

    bool getIsValid() const;
    void setIsValid(bool newIsValid);

    QString getPlacedToken() const;
    void    setPlacedToken(const QString &newPlacedToken);

    QVector<QString> getAnimals() const;
    void             setAnimals(const QVector<QString> &newAnimals);
    QVector<QString> getHabitats() const;
    void             setHabitats(const QVector<QString> &newHabitats);
    int              getRotation() const;
    void             setRotation(int newRotation);

    int  getId() const;
    void setId(int newId);

    QVariant toVariant() const override;
    void     fromVariant(const QVariant &variant) override;

    void setIndex(int newIndex);

    int getIndex() const;

  private:
    int              id;
    int              row;
    int              col;
    bool             placedTile;
    bool             isValid;
    QString          placedToken;
    QVector<QString> animals;
    QVector<QString> habitats;
    int              rotation;
    int              index;
};

#endif // TILEDATA_H
