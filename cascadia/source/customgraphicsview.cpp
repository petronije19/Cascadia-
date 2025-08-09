#include "customgraphicsview.h"

CustomGraphicsView::CustomGraphicsView(QWidget *parent) : QGraphicsView(parent), zoomFactor(1.0)
{
    setDragMode(QGraphicsView::ScrollHandDrag);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
}

void CustomGraphicsView::wheelEvent(QWheelEvent *event)
{
    const double zoomStep = 1.1;
    const double minZoom  = 0.8;
    const double maxZoom  = 2;

    if (event->angleDelta().y() > 0 && zoomFactor < maxZoom)
    {
        scale(zoomStep, zoomStep);
        zoomFactor *= zoomStep;
        if (zoomFactor > maxZoom)
        {
            zoomFactor = maxZoom;
        }
    }
    else if (event->angleDelta().y() < 0 && zoomFactor > minZoom)
    {
        scale(1.0 / zoomStep, 1.0 / zoomStep);
        zoomFactor /= zoomStep;
        if (zoomFactor < minZoom)
        {
            zoomFactor = minZoom;
        }
    }
}

void CustomGraphicsView::keyPressEvent(QKeyEvent *event)
{
    const int moveStep = 20;
    const int moveX    = (event->key() == Qt::Key_Right)  ? moveStep
                         : (event->key() == Qt::Key_Left) ? -moveStep
                                                          : 0;
    const int moveY    = (event->key() == Qt::Key_Up)     ? -moveStep
                         : (event->key() == Qt::Key_Down) ? moveStep
                                                          : 0;

    if (moveX != 0 || moveY != 0)
    {
        centerOn(mapToScene(width() / 2, height() / 2) + QPointF(moveX, moveY));
    }
    else
    {
        QGraphicsView::keyPressEvent(event);
    }
}
