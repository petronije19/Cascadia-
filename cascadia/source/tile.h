#ifndef TILE_H
#define TILE_H

#include <QString>
#include <QVector>

class Tile {
public:
    Tile();
    Tile(int tileNumber, const QVector<QString>& habitats, const QVector<QString>& animals, int rotation);

    int tileNumber() const;
    QVector<QString> habitats() const;
    QVector<QString> animals() const;
    int rotation() const;

    void setRotation(int rotation);

    void rotateClockwise();
    void rotateCounterClockwise();

    QString type() const;

private:
    int m_tileNumber;                  
    QVector<QString> m_habitats;
    QVector<QString> m_animals;
    int m_rotation;                     
};

#endif // TILE_H
