#include "token.h"
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QDebug>
#include <QBuffer>

Token::Token(){}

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

    // TODO:
    // map.insert("animal", placedToken);

    return map;
}

void Token::fromVariant(const QVariant &variant) {

    QVariantMap map = variant.toMap();

    index = map.value("index").toInt();
    radius = map.value("radius").toDouble();

    // TODO:
    // QString animal = map.value("animal").toString();
    // displayTokenImage(animal);
    // displayTokenImage("bear");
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
