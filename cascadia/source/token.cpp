#include "token.h"
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QDebug>

Token::Token(int i)
    : index(i) {

    radius = 25.0f;

    setRect(-radius, -radius, 2 * radius, 2 * radius);
    setPen(QPen(Qt::black));

    initPixmap();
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
