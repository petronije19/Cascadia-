// board.h
#ifndef BOARD_H
#define BOARD_H

#include "gameGui.h"
#include "player.h"
#include "token.h"

#include <QObject>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QLineEdit>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileInfo>
#include <QMainWindow>
#include <QStackedWidget>
#include <QMessageBox>
#include <QGraphicsPixmapItem>
#include <QGraphicsProxyWidget>

class Board : public QObject {
    Q_OBJECT
public:
    Board(QWidget *parent, const QString &backgroundColor, Player *player);
    ~Board();

    void createBoard(int i);
    QGraphicsView* createChatBox();
    void lock();
    void unlock();

    QPushButton* getReplaceDuplicateButton() const;
    QVector<std::pair<int, int>> getCentralPositions() const;
    QVector<Hexagon*> getCurrentHexagons() const;
    Player* getCurrentPlayer() const;
    QGraphicsScene* getCentralScene() const;
    QPushButton* getUsePineconeButton() const;
    QPushButton* getCancelButton() const;
    QPushButton* getConfirmButton() const;
    QPushButton* getRotateCounterClockwiseButton() const;
    QPushButton* getRotateClockwiseButton() const;
    QPushButton* getLeftArrowButton() const;
    QPushButton* getUndoButton() const;
    QPushButton* getRulesButton() const;
    QPushButton* getRightArrowButton() const;

    bool getIsMultiplayer() const;

    QPushButton* getFreeChoiceButton() const;
    QPushButton* getReplaceTokensButton() const;


    void enableCancelButton() const;
    void enableConfirmButton() const;
    void enableRotateCounterClockwiseButton() const;
    void enablegetRotateClockwiseButton() const;
    void enableUndoButton() const;
    void enableTokenButton(int i) const;
    void enableReplaceDuplicateButton() const;
    void enableFreeChoiceButton() const;
    void enableReplaceTokensButton() const;


    void disableCancelButton() const;
    void disableConfirmButton() const;
    void disableRotateCounterClockwiseButton() const;
    void disablegetRotateClockwiseButton() const;
    void disableUndoButton() const;
    void disableTokenButton(int i) const;
    void disableReplaceDuplicateButton() const;
    void disableFreeChoiceButton() const;
    void disableReplaceTokensButton() const;


    void setIsMultiplayer(bool newIsMultiplayer);
    void setCurrentPlayer(Player *newCurrentPlayer);

    QLabel* getCurrentPlayerLabel() const;

    QVector<Token*> getCurrentTokens() const;
    void updateCurrentPlayerLabel();

    QLabel *getTurnsLeftLabel() const;
    //QPushButton* getFreeChoiceButton() const;
    //void onFreeChoiceClicked();

    void setPineconeText(QLabel *newPineconeText);

    QLabel *getPineconeText() const;

signals:
    void replaceDuplicateButtonClicked();
    void cancelButtonClicked();
    void confirmButtonClicked();
    void rotateCounterClockwiseButtonClicked();
    void rotateClockwiseButtonClicked();
    void leftArrowButtonClicked();
    void undoButtonClicked();
    void rulesButtonClicked();
    void rightArrowButtonClicked();
    //void freeChoiceClicked();



private:
    QWidget* parentWidget;
    QString backgroundColor;
    QPushButton* replaceDuplicateButton;
    QPushButton* usePineconeButton;
    QVector<QGraphicsView*> views;
    QVector<std::pair<int, int>> centralPositions;
    QVector<Hexagon*> currentHexagons;
    QVector<Token*> currentTokens;
    QListWidget* chatBox;
    QLineEdit* messageInput;
    Player* currentPlayer;
    QGraphicsScene* centralScene;
    QLabel* pineconeText;
    QPushButton* cancelButton;
    QPushButton* confirmButton;
    QPushButton* rotateCounterClockwiseButton;
    QPushButton* rotateClockwiseButton;
    QLabel* turnsLeftLabel;
    QLabel* currentPlayerLabel;
    QPushButton* leftArrowButton;
    QPushButton* undoButton;
    QPushButton* rulesButton;
    QPushButton* rightArrowButton;
    bool isMultiplayer;
    //QPushButton* option2Button;

    QPushButton *freeChoiceButton;
    QPushButton *replaceTokensButton;

    QGraphicsView* createTopView();
    QGraphicsView* createCentralView();
    QGraphicsView* createBottomView();
    QGraphicsView* createRightSideView();
    QGraphicsView* createLeftSideView();
    void showEnlargedImage(const QString& imagePath);
    void showSettingsWindow();


};

#endif // BOARD_H
