#include "customgraphicsview.h"
#include "hexagongrid.h"


CustomGraphicsView::CustomGraphicsView(QWidget *parent)
    : QGraphicsView(parent), zoomFactor(1.0) {
    setDragMode(QGraphicsView::ScrollHandDrag);
}

void CustomGraphicsView::wheelEvent(QWheelEvent *event) {
    const double zoomStep = 1.15;
    const double minZoom = 0.8;
    const double maxZoom = 2.5;

    if (event->angleDelta().y() > 0 && zoomFactor < maxZoom) {
        scale(zoomStep, zoomStep);
        zoomFactor *= zoomStep;
        if (zoomFactor > maxZoom) {
            zoomFactor = maxZoom;
        }
    } else if (event->angleDelta().y() < 0 && zoomFactor > minZoom) {
        scale(1.0 / zoomStep, 1.0 / zoomStep);
        zoomFactor /= zoomStep;
        if (zoomFactor < minZoom) {
            zoomFactor = minZoom;
        }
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
        QGraphicsView::keyPressEvent(event);  // Poziva osnovnu implementaciju
    }
/* OVAJ TRANSLATE UOPSTE NE RADI, NE ZNAM ZASTO, ZA SAD JE OVO IZNAD RESENJE ZA STRELICE,
 * mozda ne treba QGraphicsView:: ispred translate, msm da moze i ne mora ovde konkretno?

void CustomGraphicsView::keyPressEvent(QKeyEvent *event) {
    const int moveStep = 20;

    switch (event->key()) {
    case Qt::Key_Up:
        // Pomeri scenu naviše
        QGraphicsView::translate(0, -moveStep);
        break;
    case Qt::Key_Down:
        // Pomeri scenu naniže
        QGraphicsView::translate(0, moveStep);
        break;
    case Qt::Key_Left:
        // Pomeri scenu ulevo
        QGraphicsView::translate(-moveStep, 0);
        break;
    case Qt::Key_Right:
        // Pomeri scenu udesno
        QGraphicsView::translate(moveStep, 0);
        break;
    default:
        QGraphicsView::keyPressEvent(event);  // Poziva osnovnu implementaciju za druge tastere
    }
*/
}




