#include "hexagon.h"
#include <cmath>
#include <QPen>
#include <QBrush>
#include <QDebug>
#include <QPainter>
#include <QGraphicsSceneMouseEvent>
#include <QRandomGenerator>
#include <QPainter>
#include <QPolygonF>
#include <QTransform>

const QStringList Hexagon::imagePaths = {
    ":/resources/tiles/desert.png",
    ":/resources/tiles/desert+lake.png",
    ":/resources/tiles/desert+swamp.png",
    ":/resources/tiles/forest.png",
    ":/resources/tiles/forest+desert.png",
    ":/resources/tiles/forest+lake.png",
    ":/resources/tiles/forest+swamp.png",
    ":/resources/tiles/lake.png",
    ":/resources/tiles/lake+mountain.png",
    ":/resources/tiles/mountain.png",
    ":/resources/tiles/mountain+desert.png",
    ":/resources/tiles/mountain+forest.png",
    ":/resources/tiles/mountain+swamp.png",
    ":/resources/tiles/swamp.png",
    ":/resources/tiles/swamp+lake.png"
};

Hexagon::Hexagon(bool isOnLeft, float hexagonSize, int row, int col)
    : QGraphicsPolygonItem(), hexagonSize(hexagonSize) {
    tileData = new TileData(row, col);

    hexagonVertices.clear();
    for (int i = 0; i < 6; ++i) {
        float angle = M_PI / 3.0 * i + M_PI / 6.0;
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
    setPen(QPen(Qt::black));

    if((row == 11 && col == 9) || (row == 12 && col == 9) || (row == 12 && col == 10)) {
        this->getTileData()->setIsValid(false);
    }
    else {
        this->getTileData()->setIsValid(false);
        setBrush(QBrush(Qt::cyan));
    }
    scene->addItem(this);
}

void Hexagon::drawHexagonView(int col, QGraphicsScene *scene) {
    float xOffset = scene->width() / 2;
    float yOffset = scene->height() / 6 * col + col * 15;

    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset + scene->width() / 5, yOffset + scene->height() / 4);
    setPolygon(polygon);

    setBrush(QBrush(QColor(138, 222, 237)));
    setPen(QPen(Qt::black));
    this->getTileData()->setIsValid(true);
    scene->addItem(this);
}

void Hexagon::setTileData(int id, bool placedTile, bool isValid, QString placedToken, QVector<QString> animals, QVector<QString> habitats, int rotation)
{
    tileData->setId(id);
    tileData->setPlacedTile(placedTile);
    tileData->setIsValid(isValid);
    tileData->setPlacedToken(placedToken);
    tileData->setAnimals(animals);
    tileData->setHabitats(habitats);
    tileData->setRotation(rotation);

    QString fileName = QString::number(id) + ".png";
    // if(habitats.size() == 2)
    //     fileName += "+" + habitats[1];
    qDebug() << "TEST " << ":/resources/tiles with tokens/startingTiles/" + fileName;
    currentPixmap = QPixmap(":/resources/tiles with tokens/startingTiles/" + fileName);
    update();
    //setCurrentPixmap(QPixmap(":/resources/tiles with tokens/startingTiles/" + fileName));
}

void Hexagon::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsPolygonItem::mousePressEvent(event);

    if(getTileData()->getIsValid()) {

        if (currentPixmap.isNull()) {
            qDebug() << "Failed to load pixmap!";
            return;
        }

        update();
    }
}

void Hexagon::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    painter->setPen(pen());
    painter->setBrush(brush());
    painter->drawPolygon(polygon());

    if (!currentPixmap.isNull()) {
        QRectF boundingBox = polygon().boundingRect();
        QPixmap scaledPixmap = currentPixmap.scaled(
            boundingBox.size().toSize(),
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
            );

        QPainterPath hexagonPath;
        hexagonPath.addPolygon(polygon());

        painter->setClipPath(hexagonPath);
        painter->drawPixmap(boundingBox.topLeft(), scaledPixmap);
    }
}

void Hexagon::setCurrentPixmap(const QPixmap &newCurrentPixmap)
{
    currentPixmap = newCurrentPixmap;
    update();
}

TileData* Hexagon::getTileData() const {
    return tileData;
}
