#include "customgraphicsview.h"

CustomGraphicsView::CustomGraphicsView(QWidget *parent)
    : QGraphicsView(parent), zoomFactor(1.0) {
    setDragMode(QGraphicsView::ScrollHandDrag);
}

void CustomGraphicsView::wheelEvent(QWheelEvent *event) {
    const double zoomStep = 1.15;
    const double minZoom = 0.1;
    const double maxZoom = 2.0;

    if (event->angleDelta().y() > 0 && zoomFactor < maxZoom) {
        scale(zoomStep, zoomStep);
        zoomFactor *= zoomStep;
    } else if (event->angleDelta().y() < 0 && zoomFactor > minZoom) {
        scale(1.0 / zoomStep, 1.0 / zoomStep);
        zoomFactor /= zoomStep;
    }
}

void CustomGraphicsView::keyPressEvent(QKeyEvent *event) {
    const int moveStep = 20;

    switch (event->key()) {
    case Qt::Key_Up:
        verticalScrollBar()->setValue(verticalScrollBar()->value() - moveStep);
        break;
    case Qt::Key_Down:
        verticalScrollBar()->setValue(verticalScrollBar()->value() + moveStep);
        break;
    case Qt::Key_Left:
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - moveStep);
        break;
    case Qt::Key_Right:
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() + moveStep);
        break;
    default:
        QGraphicsView::keyPressEvent(event);
    }
}
