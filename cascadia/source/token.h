#ifndef TOKEN_H
#define TOKEN_H

#include <QGraphicsEllipseItem>
#include <QGraphicsSceneMouseEvent>
#include <QObject>
#include <QPixmap>
#include <QStringList>

#include "serializable.h"

class Token : public QObject, public QGraphicsEllipseItem, public Serializable
{
    Q_OBJECT
  public:
    Token();
    Token(int i);
    ~Token();

    QVariant toVariant() const override;
    void     fromVariant(const QVariant &variant) override;

    void drawToken(QGraphicsScene *scene);
    void displayTokenImage(const QString &animal);

    int getIndex() const;

    QString animal() const;
    void    setAnimal(const QString &newAnimal);

  signals:
    void tokenClicked(Token *token);

  protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

  private:
    int                  index;
    float                radius;
    QPixmap              currentImage;
    QGraphicsPixmapItem *pixmapItem;
    QString              m_animal;

    void initPixmap();
};

#endif // TOKEN_H
