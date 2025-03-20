#include "hexagongrid.h"
#include <QGraphicsScene>

HexagonGrid::HexagonGrid(int rows, int cols, float hexSize)
    : rows(rows), cols(cols), hexSize(hexSize) {
    initializeHexagons();
}

HexagonGrid::HexagonGrid(){}

HexagonGrid::~HexagonGrid() {

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            delete boardTiles[row][col];
        }
    }
}

QVariant HexagonGrid::toVariant() const {

    QVariantMap map;
    map.insert("rows", rows);
    map.insert("cols", cols);
    map.insert("hexSize", hexSize);

    QVariantList matrix;
    for (const QVector<Hexagon*> &rowTiles : boardTiles) {
        QVariantList row;
        for (const Hexagon* hex : rowTiles) {
            row.append(hex->toVariant());
        }
        matrix.append(QVariant::fromValue(row));
    }
    map.insert("boardTiles", matrix);

    return map;
}

void HexagonGrid::fromVariant(const QVariant &variant) {

    QVariantMap map = variant.toMap();
    // qDebug() << "HexagonGrid::fromVariant()" << map;

    rows = map.value("rows").toInt();
    cols = map.value("cols").toInt();
    hexSize = map.value("hexSize").toFloat();

    for (QList<Hexagon *> &row : boardTiles) {
        qDeleteAll(row);
        row.clear();
    }
    boardTiles.clear();

    QVariantList matrix = map.value("boardTiles").toList();
    // qDebug() << matrix.length();
    for (const QVariant &rowVariant : matrix) {
        QVariantList rowList = rowVariant.toList();
        // qDebug() << rowList.size();
        QVector<Hexagon*> row;
        for (const QVariant &hexVariant : rowList) {
            Hexagon* hex = new Hexagon();
            hex->fromVariant(hexVariant);
            row.append(hex);
        }
        boardTiles.append(row);
    }
}

void HexagonGrid::initializeHexagons() {

    boardTiles.resize(rows);
    for (int row = 0; row < rows; ++row) {
        boardTiles[row].resize(cols);
    }

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            boardTiles[row][col] = new Hexagon(true, hexSize, row, col);
        }
    }
}

void HexagonGrid::drawSelectableTiles() {

    for(int row=0; row< rows; ++row){
        for(int col=0; col<cols; ++col){
            Hexagon* hex=boardTiles[row][col];
            TileData* tileData=hex->getTileData();

            tileData->setIsValid(false);
        }
    }

    for(int row=0; row< rows; ++row){
        for(int col=0; col<cols; ++col){
            TileData* tileData=boardTiles[row][col]->getTileData();

            if(tileData->getPlacedTile()){
                setValidNeighbours(row,col);
            }
        }
    }
}

void HexagonGrid::drawGrid(QGraphicsScene *scene) {

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            boardTiles[row][col]->drawHexagon(row, col, scene);
        }
    }

    drawSelectableTiles();
}

void HexagonGrid::setValidNeighbours(int row, int col) {

    QVector<std::pair<int, int>> neighbours;

    int colOffsetEvenRow[] = {-1, -1, 0, 1, -1, 0};
    int rowOffsetEvenRow[] = {0, -1, -1, 0, 1, 1};
    int colOffsetOddRow[] = {-1, 0, 1, 1, 0, 1};
    int rowOffsetOddRow[] = {0, -1, -1, 0, 1, 1};

    const int* colOffset = (row % 2 == 0) ? colOffsetEvenRow : colOffsetOddRow;
    const int* rowOffset = (row % 2 == 0) ? rowOffsetEvenRow : rowOffsetOddRow;

    for (int i = 0; i < 6; ++i) {
        int newRow = row + rowOffset[i];
        int newCol = col + colOffset[i];
        if (newRow >= 0 && newRow < boardTiles.size() &&
            newCol >= 0 && newCol < boardTiles[newRow].size()) {
            neighbours.append({newRow, newCol});
            Hexagon*hex=boardTiles[newRow][newCol];
            TileData* tile=hex->getTileData();

            if(!tile->getPlacedTile()){
                tile->setIsValid(true);
                hex->setBrush(QBrush(QColor(219, 224, 157)));
            }
        }
    }
}

QVector<std::pair<int, int> > HexagonGrid::getNeighbours(int row, int col) {

    QVector<std::pair<int, int>> neighbours;

    int colOffsetEvenRow[] = {-1, -1, 0, 1, -1, 0};
    int rowOffsetEvenRow[] = {0, -1, -1, 0, 1, 1};
    int colOffsetOddRow[] = {-1, 0, 1, 1, 0, 1};
    int rowOffsetOddRow[] = {0, -1, -1, 0, 1, 1};

    const int* colOffset = (row % 2 == 0) ? colOffsetEvenRow : colOffsetOddRow;
    const int* rowOffset = (row % 2 == 0) ? rowOffsetEvenRow : rowOffsetOddRow;

    for (int i = 0; i < 6; ++i) {
        int newRow = row + rowOffset[i];
        int newCol = col + colOffset[i];
        if (newRow >= 0 && newRow < boardTiles.size() &&
            newCol >= 0 && newCol < boardTiles[newRow].size()) {
            neighbours.append({newRow, newCol});
        }
    }
    return neighbours;
}

QVector<QVector<Hexagon *>> &HexagonGrid::getBoardTiles() {
    return boardTiles;
}

int HexagonGrid::getRows() const {
    return rows;
}

int HexagonGrid::getCols() const {
    return cols;
}
