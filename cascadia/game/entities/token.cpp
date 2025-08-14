#include "token.h"

#include <QBuffer>
#include <QDebug>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>

Token::Token() = default;

Token::Token(int i) : index(i)
{
    radius = 25.0f;

    setRect(-radius, -radius, 2 * radius, 2 * radius);
    setPen(QPen(Qt::black));

    initPixmap();
}

Token::~Token()
{
    if (pixmapItem && pixmapItem->parentItem() != this)
    {
        delete pixmapItem;
    }
}

auto Token::toVariant() const -> QVariant
{
    QVariantMap map;

    map.insert("index", index);
    map.insert("radius", radius);

    return map;
}

void Token::fromVariant(const QVariant &variant)
{
    QVariantMap map = variant.toMap();

    index  = map.value("index").toInt();
    radius = map.value("radius").toDouble();
}

void Token::initPixmap()
{
    pixmapItem = new QGraphicsPixmapItem(this);
}

void Token::drawToken(QGraphicsScene *scene)
{
    float xOffset = scene->width() / 2 + scene->width() / 5 - 100;
    float yOffset = scene->height() / 6 * index + scene->height() / 4;

    setPos(xOffset, yOffset);
    scene->addItem(this);
}

void Token::displayTokenImage(const QString &animal)
{
    QString fileName = animal + ".png";
    setAnimal(animal);
    currentImage = QPixmap(":/resources/tokens/" + fileName);
    pixmapItem->setPixmap(currentImage.scaled(2 * radius, 2 * radius));
    pixmapItem->setPos(-radius, -radius);
    update();
}

void Token::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    QGraphicsEllipseItem::mousePressEvent(event);
    emit tokenClicked(this);
}

auto Token::animal() const -> QString
{
    return m_animal;
}

void Token::setAnimal(const QString &newAnimal)
{
    m_animal = newAnimal;
}

auto Token::getIndex() const -> int
{
    return index;
}
