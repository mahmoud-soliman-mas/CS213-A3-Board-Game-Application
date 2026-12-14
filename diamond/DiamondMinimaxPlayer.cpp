#include "DiamondMinimaxPlayer.h"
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