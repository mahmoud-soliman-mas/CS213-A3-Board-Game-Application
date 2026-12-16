#include "Diamond.h"
#include <algorithm>
#include <cstdlib>
#include <limits>
#include <memory>
#include <vector>
#include <iostream>
#include <string>


/*      0 1 2 3 4 5 6
   0    # # # . # # #        # = outside the diamond
   1    # # . . . # #        . = playable cell
   2    # . . . . . #
   3    . . . . . . .        rows have 1, 3, 5, 7, 5, 3, 1 cells
   4    # . . . . . #        1+3+5+7+5+3+1 = 25
   5    # # . . . # #
   6    # # # . # # #
*/


DiamondBoard::DiamondBoard() : bgf::Board<char>(SIZE, SIZE, OUTSIDE) {
    for (int i = 0; i < SIZE;i++) {
        for (int j = 0; j < SIZE;j++) {
            if (std::abs(i - CENTER) + std::abs(j - CENTER) <= CENTER) {
                board[i][j] = BLANK;    // ال center من 3 
            }
        }
    }
}
// Outside cells hold '#', so they are rejected here automatically.
bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {   // باينة من اللي فوق
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == OUTSIDE) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int DiamondBoard::longest_run(char symbol, int dx, int dy) const {
    int best = 0;

    for (int x = 0; x < SIZE; ++x) {
        for (int y = 0; y < SIZE; ++y) {

            int length = 0;
            int lenx = x;
            int leny = y;

            while (in_bounds(lenx, leny) && board[lenx][leny] == symbol) {
                ++length;
                lenx += dx;
                leny += dy;
            }

            best = std::max(best, length);
        }
    }

    return best;
}
bool DiamondBoard::has_winning_shape(char symbol) const {
    const int desx[4] = { 0, 1, 1, 1 };
    const int desy[4] = { 1, 0, 1, -1 };

    int runs[4];
    for (int d = 0; d < 4;d++) {
        runs[d] = longest_run(symbol, desx[d], desy[d]);
    }

    // Need a line of 4 in one direction and a line of 3 in a DIFFERENT direction    ومش شرط 90 درجة
    for (int a = 0; a < 4; a++) {
        for (int b = 0; b < 4; b++) {
            if (a != b && runs[a] >= 4 && runs[b] >= 3) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    return has_winning_shape(player.get_symbol());
}
bool DiamondBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == TOTAL_CELLS && !has_winning_shape('X') && !has_winning_shape('O');
}
std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display = board;

    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (display[i][j] == OUTSIDE) display[i][j] = ' ';
            else if (display[i][j] == BLANK) display[i][j] = '.';
        }
    }
    return display;
}

//======================================================================================//
// consoleUI.cpp


DiamondConsoleUI::DiamondConsoleUI() 
: bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x , y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0 to 6, inside the diamond): ";


    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 ) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x , y , player.get_symbol());
}


//=====================================================================================//
// minimax.cpp

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <memory>
#include <vector>

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      me(name, symbol, bgf::PlayerType::AI),
      opponent("Opponent", (symbol == 'X') ? 'O' : 'X', bgf::PlayerType::HUMAN) {
}

// Cells near the center are part of more lines.
int DiamondMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    const auto& cells = sim_board.get_board_matrix();
    int score = 0;

    for (int i = 0; i < 7;i++) {
        for (int j = 0; j < 7;j++) {
            int value = 4 - (std::abs(i - 3) + std::abs(j - 3));   // center = 4, tips = 1

            if (cells[i][j] == me.get_symbol()) {
                score += value;
            }
            else if (cells[i][j] == opponent.get_symbol()) {
                score -= value;
            }
        }
    }
    return score;
}

// Returns a score for the board: positive = good for me, negative = bad for me.
int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const {
    // Game over cases
    if (sim_board.is_win(me)) {
        return WIN_SCORE - depth;
    }   // faster win = better
    if (sim_board.is_win(opponent)) {
        return depth - WIN_SCORE;   // slower loss = better
    }
    if (sim_board.is_draw(me)) {
        return 0;
    }

    // Looked far enough: stop and just guess
    if (depth == MAX_DEPTH) return evaluate(sim_board);

    if (is_my_turn) {
        // I try to get the HIGHEST score
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(me.get_symbol())) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        // The opponent tries to give me the LOWEST score
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent.get_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : sim_board->get_valid_moves(symbol)) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);   // next turn is the opponent's
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
