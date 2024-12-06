/*
#ifndef TOKEN_H
#define TOKEN_H


//#include <QGraphicsItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsScene>
#include <QPointF>

class Token : QGraphicsEllipseItem {
public:
    Token(float radius,int i);
    ~Token();

    void drawToken(int i,QGraphicsScene *scene);

private:
    float radius;
    int i;
    QGraphicsEllipseItem *ellipseItem;
};

#endif //TOKEN_H
*/
#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsItem>
#include <QPointF>
#include <QPolygonF>

class Token : public QGraphicsItem {  // Nasleđivanje od QGraphicsItem
public:
    Token(float radius, int i);
    ~Token();

    void drawToken(int i, QGraphicsScene *scene);

    // Implementacija ove metode je obavezna jer nasleđujemo QGraphicsItem
    QRectF boundingRect() const override {
        return boundingBox;
    }

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    float radius;
    int i;
    QPolygonF polygon;  // Poligon koji predstavlja token
    QRectF boundingBox;  // Okvir za bounding rect
};

#endif // TOKEN_H

