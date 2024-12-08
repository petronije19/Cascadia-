#ifndef LOBBY_H
#define LOBBY_H

#include <QWidget>

class Lobby : public QWidget {
    Q_OBJECT

public:
    Lobby(QWidget *parent = nullptr);
    ~Lobby();

    // void createLobby();
    // void joinLobby();


private:
    QWidget *parentWidget;
};

#endif // LOBBY_H
