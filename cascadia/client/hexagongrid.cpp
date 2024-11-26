#include "hexagongrid.h"
#include <QPainter>

HexagonGrid::HexagonGrid(int rows, int cols, float hexagonSize, QWidget* parent)
    : QWidget(parent), rows(rows), cols(cols), hexagonSize(hexagonSize) {

    for (int q = 0; q < cols; ++q) {
        for (int r = 0; r < rows; ++r) {
            hexagons.append(Hexagon(q, r, hexagonSize));
        }
    }
}

void HexagonGrid::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Definisanje veličine i orijentacije heksagona
    float hexWidth = sqrt(3) * hexagonSize;
    float hexHeight = 2 * hexagonSize;
    float offsetX = hexWidth * 3.0f / 4.0f;
    float offsetY = hexHeight;

    // Računanje pozicije za centriranje mreže
    float gridWidth = hexWidth * cols * 0.75f;
    float gridHeight = hexHeight * rows;
    QPointF center(width() / 2.0, height() / 2.0);

    // Za svaki heksagon, izračunavamo njegove ekranske koordinate
    for (const Hexagon& hex : hexagons) {
        // Pretvori q, r koordinate heksagona u ekranske koordinate
        QPointF position = hexToPixel(hex);

        // Pomeri poziciju tako da je mreža centrirana u prozoru
        position += center;

        // Postavi boju i crtanje heksagona
        painter.setBrush(hex.getColor());
        painter.setPen(Qt::black);

        QVector<QPointF> vertices = hex.getVertices();
        QPolygonF polygon(vertices);
        painter.drawPolygon(polygon);
    }
}

QPointF HexagonGrid::hexToPixel(const Hexagon &hex) const {
    // Definiši veličinu heksagona
    float hexWidth = sqrt(3) * hexagonSize;
    float hexHeight = 2 * hexagonSize;

    // Preračunaj u pikselske koordinate (koristimo axial koordinate)
    float x = hexWidth * (hex.getQ() + 0.5f * hex.getR());
    float y = hexHeight * hex.getR();

    return QPointF(x, y);
}

Hexagon* HexagonGrid::getHexagonAt(int q, int r) {
    for (Hexagon& hex : hexagons) {
        if (hex.getQ() == q && hex.getR() == r) {
            return &hex;
        }
    }
    return nullptr;
}
