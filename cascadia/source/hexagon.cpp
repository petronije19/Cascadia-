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

    QString fileName =habitats[0];
    if(habitats.size() == 2)
        fileName += "+" + habitats[1];
    //qDebug() << "TEST " << ":/resources/tiles with tokens/startingTiles/" + fileName;
    //currentPixmap = QPixmap(":/resources/tiles/"+fileName+".png");
    currentPixmap=generateImage(animals, habitats, rotation);

    //currentPixmap=QPixmap(":/resources/tiles/forest.png");
    //curPixmap=generateImage(animals, habitats, cols, rows);
    //update();
    //update();
    //setCurrentPixmap(currentPixmap);
}

QPixmap Hexagon::generateImage(QVector<QString> animals, QVector<QString> habitats, int rotation)
{
    // Dimenzije za pločicu
    int tileSize = 100;  // skaliranje neko
    int width=88;//BITNO
    int height=100;//BITNO
    int xCoord=634/100;
    int yCoord=-95/100;

    QPixmap finalImage(tileSize, tileSize);
    finalImage.fill(Qt::transparent);  // Transparentna pozadina

    QPainter painter(&finalImage);
    painter.setRenderHint(QPainter::Antialiasing, true);



    // 1. Učitaj i nacrtaj osnovni habitat
    QString habitatPath = ":/resources/tiles/";
    habitatPath += habitats[0];
    if (habitats.size() > 1) {
        habitatPath += "+" + habitats[1];
    }
    habitatPath += ".png";

    QPixmap habitatPixmap(habitatPath);

    if (!habitatPixmap.isNull()) {
        painter.drawPixmap(xCoord, yCoord, width, height, habitatPixmap);
    } else {
         qDebug() << "Failed to load habitat image:" << habitatPath;
    }

    int animalSize = width / 3;

    // 2. Dodaj slike životinja
    //ako su 3
    if (animals.size()==3) {

        QVector<QPointF> positions = {
            QPointF(width / 2 - animalSize / 2 + xCoord, height / 4.8),  // Gornja pozicija
            QPointF(width / 3 - animalSize / 2 + xCoord, height / 2.2),  // Leva pozicija
            QPointF(2 * width / 3 - animalSize / 2 + xCoord, height / 2.2)  // Desna pozicija
        };

        for (int i = 0; i < animals.size() && i < positions.size(); ++i) {
            QString animalPath = ":/resources/tokens/" + animals[i] + ".png";
            QPixmap animalPixmap(animalPath);

            if (!animalPixmap.isNull()) {
                QRectF targetRect(positions[i].x(), positions[i].y(), animalSize, animalSize);
                QRectF sourceRect = QRectF(animalPixmap.rect());
                painter.drawPixmap(targetRect, animalPixmap, sourceRect);
            } else {
                qDebug() << "Failed to load animal image:" << animalPath;
            }
        }
    }

    //ako su 2
    else if (animals.size()==2) {

        QVector<QPointF> positions = {
            QPointF(width /3  - animalSize / 3 , height/ 2 -animalSize/2),  // Leva pozicija
            QPointF(2 * width / 3 - animalSize / 3 , height / 2 -animalSize/2)  // Desna pozicija
        };

        for (int i = 0; i < animals.size() && i < positions.size(); ++i) {
            QString animalPath = ":/resources/tokens/" + animals[i] + ".png";
            QPixmap animalPixmap(animalPath);

            if (!animalPixmap.isNull()) {
                QRectF targetRect(positions[i].x(), positions[i].y(), animalSize, animalSize);
                QRectF sourceRect = QRectF(animalPixmap.rect());
                painter.drawPixmap(targetRect, animalPixmap, sourceRect);
            } else {
                qDebug() << "Failed to load animal image:" << animalPath;
            }
        }
    }

    // ako je 1
    if (animals.size()==1) {

        QVector<QPointF> positions = {

            QPointF(width / 2 - animalSize / 3 , height / 2 - animalSize/2)  //  pozicija
        };

        for (int i = 0; i < animals.size() && i < positions.size(); ++i) {
            QString animalPath = ":/resources/tokens/" + animals[i] + ".png";
            QPixmap animalPixmap(animalPath);

            if (!animalPixmap.isNull()) {
                QRectF targetRect(positions[i].x(), positions[i].y(), animalSize, animalSize);
                QRectF sourceRect = QRectF(animalPixmap.rect());
                painter.drawPixmap(targetRect, animalPixmap, sourceRect);
            } else {
                qDebug() << "Failed to load animal image:" << animalPath;
            }
        }
    }

    painter.end();


    // Rotiraj oko definisane tačke
    QPointF rotationPoint = getPolygonCenter(); // Centar poligona

    QTransform transform;
    transform.translate(rotationPoint.x(), rotationPoint.y()); // Premeštanje tačke u (0,0)
    transform.rotate(rotation);                                // Rotacija za zadati ugao
    transform.translate(-rotationPoint.x(), -rotationPoint.y()); // Vraćanje nazad




    QPixmap rotatedImage = finalImage.transformed(transform, Qt::SmoothTransformation);

    QPixmap croppedImage = rotatedImage.copy(
        (rotatedImage.width() - width) / 2,
        (rotatedImage.height() - height) / 2,
        width,
        height
        );

    return croppedImage;;
}

QPointF Hexagon::getPolygonCenter() const {
    QPolygonF poly = polygon();
    qreal centerX = 0, centerY = 0;

    for (const QPointF &point : poly) {
        centerX += point.x();
        centerY += point.y();
    }

    centerX /= poly.size();
    centerY /= poly.size();

    return QPointF(centerX, centerY);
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
        QPainterPath hexagonPath;
        hexagonPath.addPolygon(polygon());
        painter->setClipPath(hexagonPath);

        QPixmap scaledPixmap = currentPixmap.scaled(
            boundingBox.size().toSize(),
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
            );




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
