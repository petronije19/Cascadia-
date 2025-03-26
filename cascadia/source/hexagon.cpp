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
#include <QBuffer>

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

Hexagon::Hexagon(){}

Hexagon::Hexagon(const Hexagon &other)
    : QGraphicsPolygonItem(),
    hexagonSize(other.hexagonSize),
    hexagonVertices(other.hexagonVertices),
    currentPixmap(other.currentPixmap) {

    if (other.tileData) {
        tileData = new TileData(*other.tileData); // Pretpostavljamo da TileData ima copy constructor
    } else {
        tileData = nullptr;
    }

    setPolygon(QPolygonF(hexagonVertices));
}

Hexagon::~Hexagon() {
    delete tileData;
}

QVariant Hexagon::toVariant() const {

    QVariantMap map;
    map.insert("hexagonSize", hexagonSize);

    // QVector<QPointF> hexagonVertices;
    QVariantList vertices;
    for (const auto &vertix : hexagonVertices) {
        vertices.append(QVariant::fromValue(vertix)); // QPointF se moze staviti u QVariant
    }
    map.insert("vertices", vertices);

    map.insert("tileData", tileData->toVariant());

    return map;
}

void Hexagon::fromVariant(const QVariant &variant) {

    QVariantMap map = variant.toMap();
    // qDebug() << "Hexagon::fromVariant()" << map;

    hexagonSize = map.value("hexagonSize").toFloat();

    tileData = new TileData();
    tileData->fromVariant(map.value("tileData"));

    // qDebug() << tileData->getAnimals().front();

    // Rekonstruisanje slike na osnovu tileData
    generateImage(tileData->getAnimals(), tileData->getHabitats(),
                  tileData->getRotation(), tileData->getPlacedToken());
    hexagonVertices.clear();
    QVariantList vertices = map.value("vertices").toList();

    for (const QVariant &vertix : vertices) {
        hexagonVertices.push_back(vertix.toPointF());
    }
}

//Testiranje
void Hexagon::print() {
    qDebug() << "*****Hexagon print: ";
    qDebug() << hexagonSize;
    qDebug() << tileData->getHabitats();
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

    getTileData()->setId(col);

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

void Hexagon::setTileData(int id, bool placedTile, bool isValid, QString placedToken, QVector<QString> animals, QVector<QString> habitats, int rotation) {

    tileData->setId(id);
    tileData->setPlacedTile(placedTile);
    tileData->setIsValid(isValid);
    tileData->setPlacedToken(placedToken);
    tileData->setAnimals(animals);
    tileData->setHabitats(habitats);
    tileData->setRotation(rotation);

    if(habitats.size() != 0) {
        QString fileName = habitats[0];
        if(habitats.size() == 2)
            fileName += "+" + habitats[1];
        currentPixmap=generateImage(animals, habitats, rotation, placedToken);
    }
    else {
        currentPixmap = QPixmap();
        if(isValid)
            setBrush(QBrush(QColor(219, 224, 157)));
        else
            setBrush(QBrush(Qt::cyan));
    }

    update();
}

void Hexagon::setTileData(const TileData &tileData) {
    setTileData(tileData.getId(), tileData.getPlacedTile(),
                tileData.getIsValid(),tileData.getPlacedToken(),
                tileData.getAnimals(), tileData.getHabitats(),
                tileData.getRotation());
}

QPixmap Hexagon::generateImage(QVector<QString> animals, QVector<QString> habitats, int rotation, QString placedToken) {

    int tileSize = 100;
    int width=88; //BITNO
    int height=100; //BITNO
    int xCoord=6; //JOS BITNIJE
    int yCoord=0; //JOS BITNIJE

    bool placed=false;

    QPixmap finalImage(tileSize, tileSize);
    finalImage.fill(Qt::transparent);

    QPainter painter(&finalImage);
    painter.setRenderHint(QPainter::Antialiasing, true);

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
    QVector<QPointF> positions;

    if(placedToken==""){

        if (animals.size()==3) {
            positions = {
                QPointF(width / 2 - animalSize / 2 + xCoord, height / 4.8),  // Gornja pozicija
                QPointF(width / 3 - animalSize / 2 + xCoord, height / 2.2),  // Leva pozicija
                QPointF(2 * width / 3 - animalSize / 2 + xCoord, height / 2.2)  // Desna pozicija
            };
        }

        else if (animals.size()==2) {
            positions = {
                QPointF(width /3  - animalSize / 3 , height/ 2 -animalSize/2),  // Leva pozicija
                QPointF(2 * width / 3 - animalSize / 3 , height / 2 -animalSize/2)  // Desna pozicija
            };
        }

        if (animals.size()==1) {
            positions = {
                QPointF(width / 2 - animalSize / 3 , height / 2 - animalSize/2)  //  pozicija
            };
        }
        drawAnimalImages(painter,positions,animals,animalSize, placed);
    }

    else{
        placed=true;
        positions = {
            QPointF(width / 2.5 - animalSize / 3 , height / 2.5 - animalSize/2)
        };
        animalSize=width/2;
        QVector<QString> token={placedToken};
        drawAnimalImages(painter,positions,token,animalSize, placed);
    }

    painter.end();

    // Rotiraj oko definisane tačke
    QPointF rotationPoint = getPolygonCenter();
    // qDebug() << rotationPoint;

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

void Hexagon::drawAnimalImages(QPainter &painter, const QVector<QPointF> &positions, const QVector<QString> &animals, int animalSize, bool placed) {

    for (int i = 0; i < animals.size() && i < positions.size(); ++i) {
        QString animalPath;
        if(placed){
            animalPath = ":/resources/placedTokens/" + animals[i] + ".png";
        }
        else{
            animalPath = ":/resources/tokens/" + animals[i] + ".png";
        }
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

QPointF Hexagon::getPolygonCenter() const {

    QPolygonF poly = polygon();
    // TODO: proveriti zasto
    if (poly.isEmpty()) {
        qWarning() << "Polygon is empty!";
        return QPointF(0, 0);
    }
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
    emit hexagonClicked(this);

    if(getTileData()->getIsValid()) {

        if (currentPixmap.isNull()) {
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

void Hexagon::setCurrentPixmap(const QPixmap &newCurrentPixmap) {

    currentPixmap = newCurrentPixmap;
    update();
}

TileData* Hexagon::getTileData() const {
    return tileData;
}
