#include "gameGui.h"
#include "board.h"
#include "game.h"

GameGui::GameGui(Board* board, QObject* parent)
    : QObject(parent), m_board(board), m_game(nullptr) {}

void GameGui::setupUi(){

    QPushButton* replaceDuplicateButton = m_board->getReplaceDuplicateButton();

    if(replaceDuplicateButton && m_game){
        QObject::connect(replaceDuplicateButton, &QPushButton::clicked, m_game, &Game::onReplaceDuplicateButtonClicked);
    }
}

void GameGui::setGame(Game* game){
    m_game = game;
}
