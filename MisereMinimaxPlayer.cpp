#include "MisereMinimaxPlayer.h"
#include <algorithm>
#include <limits>
#include <memory>
#include <vector>

namespace {
    char opposite(char symbol) {
        return (symbol == 'X') ? 'O' : 'X';
    }
}

MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      self_probe(name, symbol, bgf::PlayerType::AI),
      opponent_probe("Opponent", opposite(symbol), bgf::PlayerType::HUMAN) {
}

int MisereMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    // Terminal states: whoever completed a line has lost.
    if (sim_board.is_lose(self_probe))     return depth - 10;
    if (sim_board.is_lose(opponent_probe)) return 10 - depth;
    if (sim_board.is_draw(self_probe))     return 0;

    const char mover = is_maximizing ? symbol : opponent_probe.get_symbol();
    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(mover)) {
        sim_board.update_board(move);
        const int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);

        best_score = is_maximizing ? std::max(best_score, score)
                                   : std::min(best_score, score);
    }
    return best_score;
}

std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : sim_board->get_valid_moves(symbol)) {
        sim_board->update_board(move);
        const int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}