#include "hexagon.h"
#include <cmath>
#include <QPen>
#include <QBrush>
#include <QDebug>
#include <QGraphicsSceneMouseEvent>
#include <QRandomGenerator>
#include <QPixmap>
#include <QPainter>
#include <QBitmap>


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
//stari kod za hexagon
/*Hexagon::Hexagon(bool isOnLeft, float hexagonSize, int row, int col)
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

    // Postavljanje početne slike na heksagon
    //currentPixmap = QPixmap(imagePaths[0]);  // Početna slika

    // Kreiramo novi pixmap item za sliku
    pixmapItem = new QGraphicsPixmapItem();
    pixmapItem->setParentItem(this);  // Postavljamo ga kao dete heksagona
    pixmapItem->setPixmap(QPixmap(imagePaths[0]));  // Postavljamo početnu sliku
}*/

//izmena 10.12.2024. radi sve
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

    currentPixmap = QPixmap(imagePaths[0]);
    if (currentPixmap.isNull()) {
        qDebug() << "Failed to load pixmap from:" << imagePaths[0];
    }

    pixmapItem = new QGraphicsPixmapItem();
    pixmapItem->setParentItem(this);

    QRectF boundingBox = QPolygonF(hexagonVertices).boundingRect();
    QPixmap scaledPixmap = currentPixmap.scaled(
        boundingBox.size().toSize(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );
    pixmapItem->setPixmap(scaledPixmap);

    QRectF pixmapRect = pixmapItem->boundingRect();
    pixmapItem->setPos(boundingBox.center() - pixmapRect.center());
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

    if ((row == 11 && col == 9) || (row == 12 && col == 9) || (row == 12 && col == 10)) {
        setBrush(QBrush(QColor(200, 0, 0)));
        tileData->setPlacedTile(true);
    } else {
        setBrush(QBrush(QColor(138, 222, 237)));
    }

    setPen(QPen(Qt::black));
    scene->addItem(this);
}

void Hexagon::drawHexagonView(int col, QGraphicsScene *scene) {
    float xOffset = scene->width() / 2;
    float yOffset = scene->height() / 6 * col;

    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset + scene->width() / 5, yOffset + scene->height() / 4);
    setPolygon(polygon);

    QPointF center(0, 0);
    for (const QPointF &point : hexagonVertices) {
        center += point;
    }
    center /= hexagonVertices.size();
    setTransformOriginPoint(center + QPointF(xOffset, yOffset));
    setRotation(60);

    QRectF boundingBox = polygon.boundingRect();
    QPixmap scaledPixmap = currentPixmap.scaled(
        boundingBox.width(),
        boundingBox.height(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );

    if (!pixmapItem) {
        pixmapItem = new QGraphicsPixmapItem(this);
    }
    pixmapItem->setPixmap(scaledPixmap);

    QRectF pixmapRect = pixmapItem->boundingRect();
    pixmapItem->setPos(
        boundingBox.center().x() - pixmapRect.width() / 2,
        boundingBox.center().y() - pixmapRect.height() / 2
        );

    setPen(QPen(Qt::black));
    scene->addItem(this);


    qDebug() << "Hexagon Center:" << center;
    qDebug() << "Bounding Box:" << boundingBox;
    qDebug() << "Pixmap Position:" << pixmapItem->pos();
}



//stari event, ne moze jer mora da se skalira slika pri promeni da bi stala u heksagon
/*void Hexagon::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsPolygonItem::mousePressEvent(event);

    int randomIndex = QRandomGenerator::global()->bounded(imagePaths.size());

    //QPixmap pixmap(imagePaths[randomIndex]);

    currentPixmap = QPixmap(imagePaths[randomIndex]);
    //setBrush(QBrush(pixmap));
    //setPixmap(currentPixmap);
    pixmapItem->setPixmap(currentPixmap);


    update();
}*/

//radi, sve okej, ubaci sliku u heksagon skaliranu
void Hexagon::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsPolygonItem::mousePressEvent(event);

    int randomIndex = QRandomGenerator::global()->bounded(imagePaths.size());
    currentPixmap = QPixmap(imagePaths[randomIndex]);

    if (currentPixmap.isNull()) {
        qDebug() << "Failed to load pixmap from:" << imagePaths[randomIndex];
        return;
    }

    QRectF boundingBox = polygon().boundingRect();

    QPixmap scaledPixmap = currentPixmap.scaled(
        boundingBox.size().toSize(),
        Qt::KeepAspectRatioByExpanding,
        Qt::SmoothTransformation
        );

    QPainterPath hexagonPath;
    hexagonPath.addPolygon(polygon());

    QPixmap maskPixmap(boundingBox.size().toSize());
    maskPixmap.fill(Qt::transparent);

    QPainter painter(&maskPixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(QBrush(Qt::white));
    painter.setPen(Qt::NoPen);
    painter.drawPath(hexagonPath.translated(-boundingBox.topLeft()));
    painter.end();

    scaledPixmap.setMask(maskPixmap.createMaskFromColor(Qt::transparent, Qt::MaskInColor));
    pixmapItem->setPixmap(scaledPixmap);

    QRectF pixmapRect = pixmapItem->boundingRect();
    pixmapItem->setPos(boundingBox.center() - pixmapRect.center());

    qDebug() << "Image changed to:" << imagePaths[randomIndex];
    qDebug() << "Pixmap Position:" << pixmapItem->pos();
}




TileData* Hexagon::getTileData() const {
    return tileData;
}
