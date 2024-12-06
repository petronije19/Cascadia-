#include "token.h"
#include <QGraphicsEllipseItem>
#include <QPen>
#include <QBrush>

Token::Token(float radius,int i)
    : radius(radius)
{
    //setFlag(QGraphicsItem::ItemIsSelectable);
}

Token::~Token()
{
}

void Token::drawToken(int i,QGraphicsScene *scene)
{
    float xOffset = scene->width() / 2 +scene->width() / 5 - 100;
    float yOffset = scene->height() / 6 * i + scene->height() / 4;

    ellipseItem = scene->addEllipse(xOffset-radius,yOffset-radius, radius *2, radius *2 ,
                                    QPen(Qt::black), QBrush(Qt::blue));
}
