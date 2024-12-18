/* //PRVOBITNI KOD NE DIRAJ
>>>>>>> feature/generator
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

//DRUGI POKUSAJJ
#include "token.h"
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QGraphicsSceneMouseEvent>
#include <QDebug>

// Konstruktor za Token
Token::Token(float radius, int i, QGraphicsScene *scene)
    : radius(radius), i(i), currentImageIndex(0) {
    // Dodajemo zastavu za selektibilnost
    setFlag(QGraphicsItem::ItemIsSelectable);
    setFlag(QGraphicsItem::ItemIsFocusable);



    // Postavljanje osnovne slike kada je token inicijalizovan
    images << ":/resources/tokens/bear.png"
           << ":/resources/tokens/elk.png"
           << ":/resources/tokens/fox.png"
           << ":/resources/tokens/hawk.png"
           << ":/resources/tokens/salmon.png";  // Dodajete putanje do vaših slika


    //QStringList images = {":/resources/tokens/bear.png", ":/resources/tokens/elk.png",
    //                           ":/resources/tokens/fox.png", ":/resources/tokens/hawk.png",
    //                            ":/resources/tokens/salmon.png"};


    // Inicijalizacija pixmape sa prvom slikom
    pixmapItem = new QGraphicsPixmapItem();
    changeImage();  // Postavljamo prvu sliku odmah

    scene->addItem(pixmapItem);
}

// Funkcija za crtanje tokena
void Token::drawToken(QGraphicsScene *scene) {
    float xOffset = scene->width() / 2 + scene->width() / 5 - 100;
    float yOffset = scene->height() / 6 * i + scene->height() / 4;

    setRect(xOffset - radius, yOffset - radius, 2 * radius, 2 * radius);
    setPen(QPen(Qt::black));
    //setBrush(QBrush(Qt::white));

    scene->addItem(this);
}

// Funkcija za promenu slike tokena
void Token::changeImage() {
    currentImageIndex = (currentImageIndex + 1) % images.size();  // Menjamo na sledeću sliku u nizu
    QPixmap pixmap(images[currentImageIndex]);
    pixmapItem->setPixmap(pixmap.scaled(50, 50));  // Prilagođavanje veličine slike
    pixmapItem->setPos(this->pos());  // Pozicioniramo sliku na isto mesto kao token
}

// Detekcija klika na token
void Token::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    QGraphicsEllipseItem::mousePressEvent(event);  // Poziva osnovnu implementaciju
    emit tokenClicked(this);  // Emituje signal kada se klikne na token
}
//DRUGI POKUSAJJ
*/
#include "token.h"
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QRandomGenerator>

Token::Token(int i)
    : index(i) {
    //displayTokenImage("bear"); // Postavljamo početnu sliku
    setTransformationMode(Qt::SmoothTransformation); // Za glatkiju transformaciju slike
}

// void Token::drawToken(int i, QGraphicsScene *scene) {
//     float xOffset = scene->width() / 2 - 100;
//     float yOffset = scene->height() / 5.2 * i + scene->height() / 5;

//     setPixmap(currentImage);
//     setPos(xOffset, yOffset);

//     scene->addItem(this);
// }

// Funkcija koja menja sliku na slučajnu
void Token::displayTokenImage(QString animal) {
    //int randomIndex = QRandomGenerator::global()->bounded(images.size()); // Biramo random indeks
    //qDebug() << "Changing image to index:" << randomIndex;

    QString fileName = animal + ".png";

    //currentImage = QPixmap(images[randomIndex]); // Postavljamo odgovarajuću sliku
    setPixmap(QPixmap(":/resources/tokens/" + fileName)); //dodata linija za azuriranje tokena, token se menja\

    update();
}

void Token::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    //qDebug() << "Token clicked!";

    // Kada se klikne na token, menja sliku
    //changeImage();
    QGraphicsPixmapItem::mousePressEvent(event); // Poziva osnovnu funkciju za obradu klika

    emit tokenClicked(this);
}

int Token::getIndex() const
{
    return index;
}
