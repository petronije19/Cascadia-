#ifndef GAMEGUI_H
#define GAMEGUI_H

#include <QObject>
#include <QPushButton>

class Board;
class Game;

class GameGui : public QObject
{
    Q_OBJECT

  public:
    explicit GameGui(Game *game, QObject *parent = nullptr);
    ~GameGui();
    void setupUi();

    void drawTiles();
    void drawTokens();

  private:
    Game *m_game;
};

#endif // GAMEGUI_H
