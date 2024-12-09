#ifndef GAMEGUI_H
#define GAMEGUI_H

#include <QObject>
#include <QPushButton>

class Board;
class Game;

class GameGui : public QObject {
    Q_OBJECT

public:
    explicit GameGui(Board* board, QObject* parent = nullptr);
    void setupUi();
    void setGame(Game* game);

public slots:
    void setTilePicture(int row, int col);

private:
    Board* m_board;
    Game* m_game;

    void connectTiles() const;
};

#endif // GAMEGUI_H
