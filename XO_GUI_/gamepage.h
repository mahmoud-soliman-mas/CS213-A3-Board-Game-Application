#pragma once
#include <QString>
#include <QWidget>
#include "boardwidget.h"
#include "gamecatalog.h"

class QFrame;
class QLabel;
class QPushButton;

// One game screen: header, board, side panel (standings, current move,
// rules, controls). It holds no game rules. A controller (GameEngine
// wrapper) will talk to it through the setters and signals below.
class GamePage : public QWidget
{
    Q_OBJECT
public:
    explicit GamePage(const GameSpec& spec, QWidget* parent = nullptr);

    const GameSpec& spec() const { return m_spec; }
    BoardWidget* board() const { return m_board; }
    QString currentChoice() const { return m_choice; }   // selected column / letter / number

    void setScores(int player1, int player2);
    void setCurrentPlayer(int index);          // 0 or 1
    void setTurnNumber(int turn);
    void setStatusText(const QString& text);   // line under the board
    void setPaused(bool paused);

signals:
    void cellClicked(int row, int col);
    void choiceSelected(const QString& choice);
    void undoRequested();
    void pauseToggled(bool paused);

private:
    QFrame* buildBoardCard();
    QFrame* buildSidePanel();
    QFrame* makePlayerRow(int index);

    GameSpec m_spec;
    BoardWidget* m_board = nullptr;
    QLabel* m_hint = nullptr;
    QLabel* m_scoreLabels[2] = { nullptr, nullptr };
    QLabel* m_currentName = nullptr;
    QLabel* m_turnLabel = nullptr;
    QPushButton* m_pauseBtn = nullptr;
    QString m_choice;
    bool m_paused = false;
};
