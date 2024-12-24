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
    QPixmap currentImage; // Holds the current image
    QStringList images = { ":/resources/tokens/bear.png", ":/resources/tokens/elk.png",
                          ":/resources/tokens/fox.png", ":/resources/tokens/hawk.png",
                          ":/resources/tokens/salmon.png" };
    QGraphicsPixmapItem *pixmapItem;
    void initPixmap();
};

#endif // TOKEN_H
