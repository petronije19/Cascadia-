#include "hexagon.h"
#include <cmath>
#include <QPen>
#include <QBrush>
#include <QDebug>
#include <QGraphicsSceneMouseEvent>
#include <QRandomGenerator>
#include <QPixmap>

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
//prvi pokusaj
/*void Hexagon::drawHexagonView(int col, QGraphicsScene *scene) {
    float xOffset = scene->width() / 2;
    float yOffset = scene->height() / 6 * col;

    // Postavljanje pozicije heksagona
    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset + scene->width() / 5, yOffset + scene->height() / 4);
    setPolygon(polygon);

    // Centriranje slike unutar heksagona
    QRectF boundingBox = polygon.boundingRect();
    QSizeF hexagonSize(boundingBox.width(), boundingBox.height());

    QPixmap scaledPixmap = currentPixmap.scaled(
        hexagonSize.toSize(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );

    if (pixmapItem == nullptr) {
        pixmapItem = new QGraphicsPixmapItem(this);  // Povezivanje slike sa heksagonom
    }
    pixmapItem->setPixmap(scaledPixmap);

    // Pozicioniranje slike unutar heksagona
    pixmapItem->setPos(
        boundingBox.center().x() - scaledPixmap.width() / 2,
        boundingBox.center().y() - scaledPixmap.height() / 2
        );

    setPen(QPen(Qt::black));
    scene->addItem(this);
}
*/
//drugi pokusaj radi ali ne stavi u okvir kako treba nego nize i desno, treba da se pomeri
void Hexagon::drawHexagonView(int col, QGraphicsScene *scene) {
    float xOffset = scene->width() / 2;
    float yOffset = scene->height() / 6 * col;

    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset + scene->width() / 5, yOffset + scene->height() / 4);
    setPolygon(polygon);

    QRectF boundingBox = polygon.boundingRect();
    QSizeF hexagonSize(boundingBox.width(), boundingBox.height());

    QPixmap scaledPixmap = currentPixmap.scaled(
        hexagonSize.toSize(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        );

    if (!pixmapItem) {
        pixmapItem = new QGraphicsPixmapItem(this);
    }
    pixmapItem->setPixmap(scaledPixmap);

    QRectF pixmapRect = pixmapItem->boundingRect();
    pixmapItem->setPos(boundingBox.center() - pixmapRect.center());  // Centriraj sliku

    setPen(QPen(Qt::black));
    scene->addItem(this);
}



void Hexagon::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsPolygonItem::mousePressEvent(event);

    int randomIndex = QRandomGenerator::global()->bounded(imagePaths.size());

    // Postavljanje nasumične slike kao pozadine heksagona
    //QPixmap pixmap(imagePaths[randomIndex]);

    currentPixmap = QPixmap(imagePaths[randomIndex]);
    //setBrush(QBrush(pixmap));
    //setPixmap(currentPixmap);
    pixmapItem->setPixmap(currentPixmap);


    // Osvežavanje prikaza
    update();
}


TileData* Hexagon::getTileData() const {
    return tileData;
}
