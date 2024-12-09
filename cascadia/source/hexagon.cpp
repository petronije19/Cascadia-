#include "hexagon.h"
#include <cmath>
#include <QPen>
#include <QBrush>
#include <QDebug>
#include <QPainter>

Hexagon::Hexagon(bool isOnLeft, float hexagonSize, int row, int col)
    : QGraphicsPolygonItem(), hexagonSize(hexagonSize) {
    tileData = new TileData(row, col);

    hexagonVertices.clear();
    for (int i = 0; i < 6; ++i) {
        float angle = M_PI / 3.0 * i;
        if (isOnLeft) {
            angle += M_PI / 6.0;
        }
        float x = hexagonSize * cos(angle);
        float y = hexagonSize * sin(angle);
        hexagonVertices.append(QPointF(x, y));
    }

    setPolygon(QPolygonF(hexagonVertices));
}

Hexagon::~Hexagon() {
    delete tileData;
}

void Hexagon::drawHexagon(int row, int col, QGraphicsScene *scene) {
    float yOffset = row * 1.5 * hexagonSize;
    float xOffset = col * sqrt(3) * hexagonSize;

    if (row % 2 == 1)
        xOffset += sqrt(3) / 2 * hexagonSize;

    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset, yOffset);
    setPolygon(polygon);

    setBrush(QBrush(QColor(138, 222, 237)));

    setPen(QPen(Qt::black));
    scene->addItem(this);
}

void Hexagon::drawHexagonView(int col, QGraphicsScene *scene) {
    float xOffset = scene->width() / 2;
    float yOffset = scene->height() / 6 * col;

    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset + scene->width() / 5, yOffset + scene->height() / 4);
    setPolygon(polygon);

    setBrush(QBrush(QColor(138, 222, 237)));
    setPen(QPen(Qt::black));
    scene->addItem(this);
}

TileData* Hexagon::getTileData() const {
    return tileData;
}

void Hexagon::setTileData(bool placedTile, bool isValid, QString placedToken, QVector<QString> animals, QVector<QString> habitats, int rotation)
{
    tileData->setPlacedTile(placedTile);
    tileData->setIsValid(isValid);
    tileData->setPlacedToken(placedToken);
    tileData->setAnimals(animals);
    tileData->setHabitats(habitats);
    tileData->setRotation(rotation);

    emit tileDataSet(tileData->getRow(), tileData->getCol());
}

void Hexagon::setBackground(const QPixmap &newBackground)
{
    background = newBackground;
    update();
}

void Hexagon::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->drawPixmap(boundingRect().toRect(), background);
    QGraphicsPolygonItem::paint(painter, option, widget);
}
