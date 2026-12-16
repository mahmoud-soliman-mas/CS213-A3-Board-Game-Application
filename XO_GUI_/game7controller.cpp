#include "game7controller.h"
#include "gamepage.h"

#include <QTimer>

Game7Controller::Game7Controller(GamePage* page, QObject* parent)
    : QObject(parent), m_page(page)
{
    // Game 7 is played on a 4x4 board
    m_page->board()->setLayoutSpec(4, 4, BoardShape::Rectangle);

    connect(m_page, &GamePage::cellClicked, this, &Game7Controller::onCellClicked);
    connect(m_page, &GamePage::undoRequested, this, &Game7Controller::onUndo);

    newGame();
}

void Game7Controller::rebuild()
{
    m_board = std::make_shared<Game7_Board>();
    m_players[0] = std::make_shared<bgf::Player<char>>("Player X", 'X', bgf::PlayerType::HUMAN);
    m_players[1] = std::make_shared<Game7_MinMaxPlayer>("Player O", 'O');
    m_engine = std::make_unique<bgf::GameEngine<char>>(m_board, m_players);
}

void Game7Controller::newGame()
{
    rebuild();
    m_history.clear();
    m_selRow = m_selCol = -1;
    refresh();
    m_page->setStatusText("Select one of your pieces, then click an adjacent empty cell.");
    playAiIfNeeded();
}

void Game7Controller::refresh()
{
    const auto matrix = m_engine->get_board().get_display_matrix();
    for (int r = 0; r < static_cast<int>(matrix.size()); ++r) {
        for (int c = 0; c < static_cast<int>(matrix[r].size()); ++c) {
            const char ch = matrix[r][c];
            m_page->board()->setCell(r, c, ch == ' ' ? QString() : QString(QChar(ch)));
        }
    }
    const bool xTurn = m_engine->get_current_player().get_symbol() == 'X';
    m_page->setCurrentPlayer(xTurn ? 0 : 1);
    m_page->setTurnNumber(m_engine->get_board().get_n_moves() + 1);
    m_page->setScores(m_scores[0], m_scores[1]);
}

bool Game7Controller::isHumanTurn() const
{
    return m_engine->get_current_player().get_type() == bgf::PlayerType::HUMAN;
}

void Game7Controller::onCellClicked(int row, int col)
{
    if (m_busy || m_engine->get_status() != bgf::GameStatus::IN_PROGRESS || !isHumanTurn())
        return;

    const auto& board = m_engine->get_board();
    if (!board.in_bounds(row, col)) return;

    const char sym = m_engine->get_current_player().get_symbol();

    // 1st click: pick one of your own pieces
    if (board.get_cell(row, col) == sym) {
        m_selRow = row;
        m_selCol = col;
        m_page->setStatusText(QString("Piece (%1,%2) selected. Now click an adjacent empty cell.")
                                  .arg(row).arg(col));
        return;
    }

    if (m_selRow < 0) {
        m_page->setStatusText("Click one of your own pieces first.");
        return;
    }

    // 2nd click: destination
    bgf::Move<char> move(row, col, sym, m_selRow, m_selCol);
    if (!m_engine->submit_move(move)) {
        m_page->setStatusText("Illegal move: move one square (up, down, left or right) into an empty cell.");
        return;
    }

    m_history.push_back(move);
    m_selRow = m_selCol = -1;
    afterMove(sym);
}

void Game7Controller::afterMove(char mover)
{
    refresh();

    if (m_engine->get_status() != bgf::GameStatus::IN_PROGRESS) {
        if (m_engine->get_status() == bgf::GameStatus::WIN)
            ++m_scores[mover == 'X' ? 0 : 1];
        refresh();

        const QString msg = QString::fromStdString(m_engine->get_status_message());
        m_page->setStatusText(msg + "  New match starting...");
        emit matchFinished("Game 7: " + msg);

        m_busy = true;
        QTimer::singleShot(2500, this, [this] {
            m_busy = false;
            newGame();
        });
        return;
    }

    m_page->setStatusText(isHumanTurn() ? "Your turn: select a piece, then a destination."
                                        : "Computer is thinking...");
    playAiIfNeeded();
}

void Game7Controller::playAiIfNeeded()
{
    if (m_engine->get_status() != bgf::GameStatus::IN_PROGRESS || isHumanTurn())
        return;

    m_busy = true;
    QTimer::singleShot(450, this, [this] {
        const char sym = m_engine->get_current_player().get_symbol();
        auto move = m_players[sym == 'X' ? 0 : 1]->choose_move();
        m_busy = false;

        if (!move || !m_engine->submit_move(*move)) {
            m_page->setStatusText("Computer has no legal move.");
            return;
        }
        m_history.push_back(*move);
        afterMove(sym);
    });
}

void Game7Controller::onUndo()
{
    if (m_busy || m_history.empty()) return;

    // Undo back to the last position where a human is to move.
    auto kept = m_history;
    bgf::Move<char> popped = kept.back();
    kept.pop_back();
    while (!kept.empty() &&
           m_players[popped.get_symbol() == 'X' ? 0 : 1]->get_type() != bgf::PlayerType::HUMAN) {
        popped = kept.back();
        kept.pop_back();
    }

    // The engine can't rewind, so rebuild it and replay the kept moves.
    rebuild();
    m_history.clear();
    for (const auto& mv : kept) {
        m_engine->submit_move(mv);
        m_history.push_back(mv);
    }
    m_selRow = m_selCol = -1;
    refresh();
    m_page->setStatusText("Move undone.");
}
