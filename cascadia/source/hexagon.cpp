#include "hexagon.h"
#include <cmath>
#include <QPen>
#include <QBrush>
#include <QDebug>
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
        float angle = M_PI / 3.0 * i + (M_PI / 6.0);
        float x = hexagonSize * cos(angle);
        float y = hexagonSize * sin(angle);
        hexagonVertices.append(QPointF(x, y));
    }

    setPolygon(QPolygonF(hexagonVertices));

    // currentPixmap = QPixmap(imagePaths[0]);
    // if (currentPixmap.isNull()) {
    //     qDebug() << "Failed to load pixmap from:" << imagePaths[0];
    // }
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
    setBrush(QBrush(Qt::cyan));

    this->getTileData()->setIsValid(false);
    scene->addItem(this);
}

void Hexagon::drawHexagonView(int col, QGraphicsScene *scene) {
    float xOffset = scene->width() / 2;
    float yOffset = scene->height() / 6 * col;

    QPolygonF polygon(hexagonVertices);

    // Kreiraj QTransform objekat za rotaciju poligona za 30 stepeni
    //QTransform transform;
    //transform.rotate(30);  // Rotiraj za 30 stepeni

    // Primeni rotaciju na poligon
    //polygon = transform.map(polygon);

    polygon.translate(xOffset + scene->width() / 5, yOffset + scene->height() / 4);
   // polygon.rotate(30);
    setPolygon(polygon);
    setPen(QPen(Qt::black));

    this->getTileData()->setIsValid(true);
    scene->addItem(this);
}

void Hexagon::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsPolygonItem::mousePressEvent(event);

    if(this->getTileData()->getIsValid()) {
        int randomIndex = QRandomGenerator::global()->bounded(imagePaths.size());
        currentPixmap = QPixmap(imagePaths[randomIndex]);

        if (currentPixmap.isNull()) {
            qDebug() << "Failed to load pixmap from:" << imagePaths[randomIndex];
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

        // Pomeri u centar poligona, rotiraj, pa vrati
        //painter->translate(boundingBox.center());  // Pomeri koordinatni sistem u centar poligona
        //painter->rotate(30);  // Rotiraj sliku za 30 stepeni
        //painter->translate(-boundingBox.center());  // Vratimo koordinatni sistem na početak


        painter->drawPixmap(boundingBox.topLeft(), scaledPixmap);
    }
}

TileData* Hexagon::getTileData() const {
    return tileData;
}
