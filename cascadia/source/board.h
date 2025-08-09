#ifndef BOARD_H
#define BOARD_H

#include <QDialog>
#include <QFileInfo>
#include <QGraphicsPixmapItem>
#include <QGraphicsProxyWidget>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMainWindow>
#include <QMessageBox>
#include <QObject>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

#include "gameGui.h"
#include "player.h"
#include "token.h"

class Board : public QObject
{
    Q_OBJECT
  public:
    Board(QWidget *parent, const QString &backgroundColor, Player *player);
    ~Board();

    void           createBoard(int i);
    QGraphicsView *createChatBox();
    void           updateCurrentPlayerLabel();

    void lock();
    void unlock();

    QPushButton                 *getReplaceDuplicateButton() const;
    QVector<std::pair<int, int>> getCentralPositions() const;
    QVector<Hexagon *>           getCurrentHexagons() const;
    Player                      *getCurrentPlayer() const;
    QGraphicsScene              *getCentralScene() const;
    QPushButton                 *getUsePineconeButton() const;
    QPushButton                 *getCancelButton() const;
    QPushButton                 *getConfirmButton() const;
    QPushButton                 *getRotateCounterClockwiseButton() const;
    QPushButton                 *getRotateClockwiseButton() const;
    QPushButton                 *getScoreButton() const;
    QPushButton                 *getLeftArrowButton() const;
    QPushButton                 *getUndoButton() const;
    QPushButton                 *getRulesButton() const;
    QPushButton                 *getRightArrowButton() const;
    QPushButton                 *getForceEndTurn() const;
    QLabel                      *getCurrentPlayerLabel() const;
    QVector<Token *>             getCurrentTokens() const;
    QLabel                      *getTurnsLeftLabel() const;
    QLabel                      *getPineconeText() const;
    bool                         getIsMultiplayer() const;
    QPushButton                 *getFreeChoiceButton() const;
    QPushButton                 *getReplaceTokensButton() const;
    QDialog                     *getPineconeDialog() const;

    void setIsMultiplayer(bool newIsMultiplayer);
    void setCurrentPlayer(Player *newCurrentPlayer);
    void setPineconeText(QLabel *newPineconeText);

    void enableCancelButton() const;
    void enableConfirmButton() const;
    void enableRotateCounterClockwiseButton() const;
    void enablegetRotateClockwiseButton() const;
    void enableUndoButton() const;
    void enableTokenButton(int i) const;
    void enableReplaceDuplicateButton() const;
    void enablePineconeButton() const;
    void enableScoreButton() const;
    void enableFreeChoiceButton() const;
    void enableReplaceTokensButton() const;
    void enableForceEndTurn() const;

    void disableCancelButton() const;
    void disableConfirmButton() const;
    void disableRotateCounterClockwiseButton() const;
    void disablegetRotateClockwiseButton() const;
    void disableUndoButton() const;
    void disableTokenButton(int i) const;
    void disableReplaceDuplicateButton() const;
    void disablePineconeButton() const;
    void disableFreeChoiceButton() const;
    void disableReplaceTokensButton() const;
    void disableForceEndTurn() const;

    void setCurrentTokens(const QVector<Token *> &newCurrentTokens);
    void setCurrentHexagons(const QVector<Hexagon *> &newCurrentHexagons);

    QWidget *getParentWidget() const;

    void showGrid(HexagonGrid *newGrid);

    HexagonGrid *getGrid() const;

  public slots:
    void on_messageReceived(const QString &username, const QString &message);
    void on_turnStart();

  signals:
    void messageEntered(const QString &message);

  private:
    QWidget                     *parentWidget;
    HexagonGrid                 *grid;
    QString                      backgroundColor;
    QPushButton                 *replaceDuplicateButton;
    QPushButton                 *usePineconeButton;
    QPushButton                 *scoreButton;
    QVector<QGraphicsView *>     views;
    QVector<std::pair<int, int>> centralPositions;
    QVector<Hexagon *>           currentHexagons;
    QVector<Token *>             currentTokens;
    QListWidget                 *chatBox;
    QLineEdit                   *messageInput;
    Player                      *currentPlayer;
    QGraphicsScene              *centralScene;
    QLabel                      *pineconeText;
    QPushButton                 *cancelButton;
    QPushButton                 *confirmButton;
    QPushButton                 *rotateCounterClockwiseButton;
    QPushButton                 *rotateClockwiseButton;
    QLabel                      *turnsLeftLabel;
    QLabel                      *currentPlayerLabel;
    QPushButton                 *leftArrowButton;
    QPushButton                 *undoButton;
    QPushButton                 *rulesButton;
    QPushButton                 *rightArrowButton;
    QPushButton                 *forceEndTurn;
    QPushButton                 *freeChoiceButton;
    QPushButton                 *replaceTokensButton;
    QDialog                     *pineconeDialog;
    bool                         isMultiplayer;
    bool                         m_locked;

    QWidget            *container      = nullptr;
    QLabel             *turnLabel      = nullptr;
    QLabel             *gifLabel       = nullptr;
    QPropertyAnimation *flashAnimation = nullptr;

    QGraphicsView *createTopView();
    QGraphicsView *createCentralView();
    QGraphicsView *createBottomView();
    QGraphicsView *createRightSideView();
    QGraphicsView *createLeftSideView();
    void           showEnlargedImage(const QString &imagePath);
    void           showSettingsWindow();
};

#endif // BOARD_H
