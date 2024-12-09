#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsEllipseItem>


class Token : public QGraphicsEllipseItem {
public:
    Token(float radius, int i);
    void drawToken(int i, QGraphicsScene *scene);


private:
    float radius;
    int i;

};

#endif // TOKEN_H
