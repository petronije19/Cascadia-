#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsEllipseItem>
#include <QPixmap>
#include <QStringList>
#include <QObject>
#include <QGraphicsSceneMouseEvent>

class Token : public QObject, public QGraphicsEllipseItem {
    Q_OBJECT
public:
    Token(int i);
    void drawToken(QGraphicsScene *scene);
    void displayTokenImage(const QString &animal);

    int getIndex() const;

signals:
    void tokenClicked(Token* token);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    int index;
    float radius;
    QPixmap currentImage;
    QGraphicsPixmapItem *pixmapItem;
    void initPixmap();
};

#endif // TOKEN_H
