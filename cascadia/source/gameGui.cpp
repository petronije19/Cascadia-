#include "gameGui.h"
#include "board.h"
#include "game.h"

GameGui::GameGui(Board* board, QObject* parent)
    : QObject(parent), m_board(board), m_game(nullptr) {
    connectTiles();
}

void GameGui::setupUi(){

    QPushButton* replaceDuplicateButton = m_board->getReplaceDuplicateButton();

    if(replaceDuplicateButton && m_game){
        QObject::connect(replaceDuplicateButton, &QPushButton::clicked, m_game, &Game::onReplaceDuplicateButtonClicked);
    }
}

void GameGui::setGame(Game* game){
    m_game = game;
}

void GameGui::setTilePicture(int row, int col)
{
    Hexagon *tile = m_board->getHexagonGrid()->getBoardTiles()[row][col];
    qDebug() << row << col;
    // Na osnovu podataka iz tile (koji su prethodno azurirani) zakljuciti koja slika se koristi
    //QPixmap background(":/putanja/do/slike.png");
    QPixmap background(":/resources/tiles/desert.png");
    tile->setBackground(background);
}

void GameGui::connectTiles() const
{
    for(auto &vt : m_board->getHexagonGrid()->getBoardTiles())
        for(auto *t : vt)
            QObject::connect(t, &Hexagon::tileDataSet, this, &GameGui::setTilePicture);
}
