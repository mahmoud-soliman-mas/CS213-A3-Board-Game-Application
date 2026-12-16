#pragma once

#include <QObject>
#include <QString>
#include <array>
#include <memory>
#include <vector>

#include "BoardGame_Framework.h"
#include "Game7.h"

class GamePage;

// Connects the Game 7 screen (GamePage) to the game logic (GameEngine).
// Human = Player X, Computer (minimax) = Player O.
class Game7Controller : public QObject
{
    Q_OBJECT
public:
    explicit Game7Controller(GamePage* page, QObject* parent = nullptr);

signals:
    void matchFinished(const QString& text);

private slots:
    void onCellClicked(int row, int col);
    void onUndo();

private:
    void rebuild();            // fresh board + players + engine
    void newGame();
    void refresh();            // engine state -> screen
    void afterMove(char mover);
    void playAiIfNeeded();
    bool isHumanTurn() const;

    GamePage* m_page;
    std::shared_ptr<Game7_Board> m_board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> m_players;
    std::unique_ptr<bgf::GameEngine<char>> m_engine;
    std::vector<bgf::Move<char>> m_history;

    int m_selRow = -1;
    int m_selCol = -1;
    int m_scores[2] = { 0, 0 };
    bool m_busy = false;       // AI thinking or waiting for the next match
};
