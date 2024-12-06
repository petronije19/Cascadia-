/*
#include "token.h"
#include <QGraphicsEllipseItem>
#include <QPen>
#include <QBrush>

Token::Token(float radius,int i)
    : radius(radius)
{
   // setFlag(QGraphicsItem::ItemIsSelectable);
}

Token::~Token()
{
}

void Token::drawToken(int i, QGraphicsScene *scene)
{
    float xOffset = scene->width() / 2 +scene->width() / 5 - 100;
    float yOffset = scene->height() / 6 * i + scene->height() / 4;

    ellipseItem = scene->addEllipse(xOffset-radius,yOffset-radius, radius *2, radius *2 ,
                                    QPen(Qt::black), QBrush(Qt::blue));
}
*/
#include "token.h"
#include <QGraphicsScene>
#include <QPen>
#include <QBrush>
#include <cmath>
#include <QPainter>

Token::Token(float radius, int i)
    : radius(radius), polygon(), boundingBox(-radius, -radius, 2 * radius, 2 * radius)
{
    // Postavljanje flag-a da objekat bude selektovan
    setFlag(QGraphicsItem::ItemIsSelectable);  // Omogućava selektovanje
    setFlag(QGraphicsItem::ItemIsMovable);     // Omogućava pomeranje
}

Token::~Token()
{
    // Nema potrebe za ručnim brisanjem polygon-a jer QGraphicsItem upravlja memorijom
}

void Token::drawToken(int i, QGraphicsScene *scene)
{
    // Pozicija centra (ovo možete prilagoditi kako želite)
    float xOffset = scene->width() / 2 + scene->width() / 5 - 100;
    float yOffset = scene->height() / 6 * i + scene->height() / 4;

    QPointF center(xOffset, yOffset);
    int numPoints = 100;  // Broj tačaka za preciznost kruga

    polygon.clear();  // Očistite prethodni poligon

    // Kreiranje tačaka koje formiraju približeni krug
    for (int j = 0; j < numPoints; ++j) {
        float angle = (j * 2 * M_PI) / numPoints;  // Ugao za svaku tačku
        QPointF point(center.x() + radius * cos(angle), center.y() + radius * sin(angle));
        polygon << point;
    }

    // Zatvaranje poligona (povezivanje poslednje tačke sa prvom)
    polygon << polygon.first();

    scene->addItem(this);  // Dodavanje objekta u scenu
}

void Token::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->setPen(QPen(Qt::black));       // Crna ivica
    painter->setBrush(QBrush(Qt::blue));    // Plava boja unutrašnjosti
    painter->drawPolygon(polygon);          // Crtanje poligona
}

