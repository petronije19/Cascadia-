/* //PRVOBITNI KOD NE DIRAJ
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
*/
#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsEllipseItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QObject>
#include <QStringList>
#include <QPixmap>

class Token : public QObject, public QGraphicsEllipseItem {
    Q_OBJECT

public:
    Token(float radius, int i, QGraphicsScene *scene);
    void drawToken(QGraphicsScene *scene);
    void changeImage();  // Slot koji menja sliku na tokenu

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;  // Detekcija klika na token

signals:
    void tokenClicked(Token* token);  // Signal kada se klikne na token

private:
    float radius;  // Radius za elipsu
    int i;  // Indeks tokena
    QStringList images;  // Lista slika koje će se koristiti za tokene
    int currentImageIndex;  // Indeks trenutne slike
    QGraphicsPixmapItem* pixmapItem;  // Korišćenje Pixmap za prikaz slika
};

#endif // TOKEN_H
