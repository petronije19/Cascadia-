#ifndef CUSTOMGRAPHICSVIEW_H
#define CUSTOMGRAPHICSVIEW_H

#include <QGraphicsView>
#include <QKeyEvent>
#include <QScrollBar>
#include <QWheelEvent>

class CustomGraphicsView : public QGraphicsView {
    Q_OBJECT

   public:
    explicit CustomGraphicsView(QWidget* parent = nullptr);

   protected:
    void wheelEvent(QWheelEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

   private:
    double zoomFactor;
};

#endif  // CUSTOMGRAPHICSVIEW_H
