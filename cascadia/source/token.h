/* //PRVOBITNI KOD NE DIRAJ
>>>>>>> feature/generator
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

//////DRUGI POKUSAJJJ
#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsEllipseItem>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QObject>
#include <QStringList>
#include <QPixmap>
#include <QGraphicsSceneMouseEvent>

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
///DRUGI POKUSAJJJJ
*/
#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QStringList>

class Token : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    Token(int i);
    void drawToken(int i, QGraphicsScene *scene);
    void displayTokenImage(QString animal); // Funkcija za menjanje slike

    int getIndex() const;

signals:
    void tokenClicked(Token* token);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override; // Obrada klika

private:
    int index;
    QPixmap currentImage; // Držimo trenutno postavljenu sliku
    const QStringList images = { ":/resources/tokens/bear.png", ":/resources/tokens/elk.png",
                                  ":/resources/tokens/fox.png", ":/resources/tokens/hawk.png",
                                    ":/resources/tokens/salmon.png" }; // Lista slika
};

#endif // TOKEN_H
