#include "hexagon.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Hexagon::Hexagon(int q, int r, float size, QColor color)
    : q(q), r(r), size(size), color(color) {}

int Hexagon::getQ() const {
    return q;
}

int Hexagon::getR() const {
    return r;
}

QPointF Hexagon::getCenter() const {
    // Izracunavanje središta na osnovu axial koordinata
    float x = size * 3.0f / 2.0f * q;
    float y = size * sqrt(3.0f) * (r + q / 2.0f);
    return QPointF(x, y);
}

QVector<QPointF> Hexagon::getVertices() const {
    QVector<QPointF> vertices;
    QPointF center = getCenter();
    for (int i = 0; i < 6; ++i) {
        float angle = M_PI / 3.0 * i + M_PI / 6.0;
        float x = center.x() + size * cos(angle);
        float y = center.y() + size * sin(angle);
        vertices.append(QPointF(x, y));
    }
    return vertices;
}

void Hexagon::setColor(const QColor& color) {
    this->color = color;
}

QColor Hexagon::getColor() const {
    return color;
}
