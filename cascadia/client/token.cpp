#include "token.h"
#include <QGraphicsScene>
#include <QPen>
#include <QBrush>
#include <cmath>


Token::Token(float radius, int i)
    : radius(radius), i(i) {
    setFlag(QGraphicsItem::ItemIsSelectable);
}

void Token::drawToken(int i, QGraphicsScene *scene)
{
    float xOffset = scene->width() / 2 + scene->width() / 5 - 100;
    float yOffset = scene->height() / 6 * i + scene->height() / 4;

    setRect(xOffset - radius, yOffset - radius, 2 * radius, 2 * radius);

    setPen(QPen(Qt::black));
    setBrush(QBrush(Qt::blue));


    scene->addItem(this);
}

