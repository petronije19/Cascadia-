#include "token.h"
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QDebug>
#include <QBuffer>

Token::Token(int i)
    : index(i) {

    radius = 25.0f;

    setRect(-radius, -radius, 2 * radius, 2 * radius);
    setPen(QPen(Qt::black));

    initPixmap();
}

QVariant Token::toVariant() const {

    QVariantMap map;

    map.insert("index", index);
    map.insert("radius", radius);

    // Serijalizacija QPixmap u QByteArray
    QByteArray pixmapData;
    QBuffer buffer(&pixmapData);
    buffer.open(QIODevice::WriteOnly);
    currentImage.save(&buffer, "PNG");
    map.insert("currentImage", pixmapData);

    // Serijalizacija QGraphicsPixmapItem *pixmapItem
    // (uzima se QPixmap iz njega)
    if (pixmapItem) {
        QByteArray pixmapItemData;
        QBuffer bufferItem(&pixmapItemData);
        bufferItem.open(QIODevice::WriteOnly);
        pixmapItem->pixmap().save(&bufferItem, "PNG");
        map.insert("pixmapItem", pixmapItemData);
    }

    return map;
}

void Token::fromVariant(const QVariant &variant) {

    QVariantMap map = variant.toMap();

    index = map.value("index").toInt();
    radius = map.value("radius").toDouble();

    QByteArray pixmapData = map.value("currentPixmap").toByteArray();
    currentImage.loadFromData(pixmapData, "PNG");

    if (map.contains("pixmapItem")) {
        QByteArray pixmapItemData = map.value("pixmapItem").toByteArray();
        QPixmap pixmap;
        pixmap.loadFromData(pixmapItemData, "PNG");

        if (!pixmap.isNull()) {
            pixmapItem = new QGraphicsPixmapItem(pixmap);
        }
    }
}

void Token::initPixmap() {
    pixmapItem = new QGraphicsPixmapItem(this);
}

void Token::drawToken(QGraphicsScene *scene) {

    float xOffset = scene->width() / 2 + scene->width() / 5 - 100;
    float yOffset = scene->height() / 6 * index + scene->height() / 4;

    setPos(xOffset, yOffset);
    scene->addItem(this);
}

void Token::displayTokenImage(const QString &animal) {

    QString fileName = animal + ".png";
    currentImage = QPixmap(":/resources/tokens/" + fileName);
    pixmapItem->setPixmap(currentImage.scaled(2 * radius, 2 * radius));
    pixmapItem->setPos(-radius, -radius);
    update();
}

void Token::mousePressEvent(QGraphicsSceneMouseEvent *event) {

    QGraphicsEllipseItem::mousePressEvent(event);
    emit tokenClicked(this);
}

int Token::getIndex() const {
    return index;
}
