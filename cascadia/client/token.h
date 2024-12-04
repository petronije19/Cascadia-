#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsEllipseItem>
#include <QGraphicsScene>
#include <QPointF>

class Token {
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
