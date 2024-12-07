#include "mainwindow.h"
#include "setupGame.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    int numOfPlayers = 3;
    std::vector<std::string> playerNames = {"Kiza", "Milica", "Petar"};

    try {
        SetupGame game(numOfPlayers, playerNames);

        qDebug() << "Number of players:" << game.numOfPlayers();
        for (const auto& name : game.playerNames()) {
            qDebug() << "Player:" << QString::fromStdString(name);
        }

        auto allTokens = game.allTokens();
        qDebug() << "All tokens count:" << allTokens.size();

        auto currentTokens = game.currentTokens();
        qDebug() << "Current tokens count:" << currentTokens.size();

        auto allTiles = game.allTiles();
        qDebug() << "All tiles count:" << allTiles.size();

        auto currentTiles = game.currentTiles();
        qDebug() << "Current tiles count:" << currentTiles.size();

    } catch (const std::exception& e) {
        qDebug() << "Exception occurred:" << e.what();
    }


    MainWindow w;
    w.show();
    return a.exec();

}
