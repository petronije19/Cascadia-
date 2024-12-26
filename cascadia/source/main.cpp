#include "controller.h"
#include "mainwindow.h"
#include "setupGame.h"
#include "setupPlayers.h"
#include "hexagon.h"
#include <QApplication>
#include <QVector>
#include <QString>
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    // int numOfPlayers = 3;
    // std::vector<std::string> playerNames = {"Kiza", "Milica", "Petar"};
    // QVector<QString> playerNames2 = {"Kiza", "Milica", "Petar"};

    // try {
    //     SetupPlayers sp(playerNames2);
    //     QVector<Player*> playerOrder = sp.playerOrder();
    //     for(const auto& p : playerOrder){
    //         qDebug() << p->playerId() << p->playerName();
    //         QVector<QVector<Hexagon *>> tiles = p->hexagonGrid()->getBoardTiles();
    //         for(auto& vecHex : tiles){
    //             for(auto* hex : vecHex){
    //                 TileData* tile = hex->getTileData();
    //                 if(tile->getRow() == 11 and tile->getCol() == 9){
    //                     qDebug() << tile->getRotation();
    //                     for(const auto& str : tile->getHabitats()){
    //                         qDebug() << str;
    //                     }
    //                 }
    //                 else if(tile->getRow() == 12 and tile->getCol() == 9){
    //                     qDebug() << tile->getRotation();
    //                     for(const auto& str : tile->getHabitats()){
    //                         qDebug() << str;
    //                     }
    //                 }
    //                 else if(tile->getRow() == 12 and tile->getCol() == 10){
    //                     qDebug() << tile->getRotation();
    //                     for(const auto& str : tile->getHabitats()){
    //                         qDebug() << str;
    //                     }
    //                 }
    //             }
    //         }
    //     }

    //     SetupGame game(numOfPlayers, playerNames);

    //     qDebug() << "Number of players:" << game.numOfPlayers();
    //     for (const auto& name : game.playerNames()) {
    //         qDebug() << "Player:" << QString::fromStdString(name);
    //     }

    //     auto allTokens = game.allTokens();
    //     qDebug() << "All tokens count:" << allTokens.size();

    //     auto currentTokens = game.currentTokens();
    //     qDebug() << "Current tokens count:" << currentTokens.size();

    //     auto allTiles = game.allTiles();
    //     qDebug() << "All tiles count:" << allTiles.size();

    //     auto currentTiles = game.currentTiles();
    //     qDebug() << "Current tiles count:" << currentTiles.size();
    // } catch (const std::exception& e) {
    //     qDebug() << "Exception occurred:" << e.what();
    // }

    Controller controller;
    // MainWindow w;
    // w.show();
    return a.exec();

}
