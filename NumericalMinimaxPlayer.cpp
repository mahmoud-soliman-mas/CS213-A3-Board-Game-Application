#include "NumericalMinimaxPlayer.h"

#include <algorithm>
#include <limits>
#include <utility>

NumericalMinimaxPlayer::NumericalMinimaxPlayer(std::string name, int symbol)
    : bgf::Player<int>(name , symbol , bgf::PlayerType::AI),
      opponent("Opponent" , (symbol % 2 == 1) ? 2 : 1 , bgf::PlayerType::AI) {}



// Move ordering

std::vector<bgf::Move<int>> NumericalMinimaxPlayer::ordered_moves(bgf::Board<int>& board, int side) const {
    const bgf::Player<int>& current_player = (side % 2 == symbol % 2) ? static_cast<const bgf::Player<int>&> (*this) : opponent;

    std::vector<std::pair<int , bgf::Move<int>>> scored;
    for (const auto& m : board.get_valid_moves(side)) {
        int score = 0;

        if (board.update_board(m)) {
            if (board.is_win(current_player)) score += 1000; // immediate win
            board.undo_move(m);                              // always restore the board
        }
        if (m.get_x() == 1 && m.get_y() == 1) score += 3;                        // center
        else if (m.get_x() % 2 == 0 && m.get_y() % 2 == 0) score += 2;            // corner
        if (m.get_symbol() == 5) score += 1;                                      // 5 is in the most lines

        scored.emplace_back(score, m);   
    }

    std::stable_sort(scored.begin(), scored.end() , [](const auto& a, const auto& b) {return a.first > b.first; });
    std::vector<bgf::Move<int>> result;
    for (auto& p : scored) result.push_back(p.second);
    return result;
}


// Minimax with alpha-beta.
// maximizing لو  true  -> it's the AI's turn to move in this position   حسب ال implementation 
// maximizing لو  false -> it's the opponent's turn to move  

int NumericalMinimaxPlayer::minimax(bgf::Board<int>& board, int depth, int ply, bool maximizing , int alpha , int beta) {
    const bgf::Player<int>* mover = maximizing ? this : &opponent;

    std::vector<bgf::Move<int>> moves = ordered_moves(board, mover->get_symbol());
    if (moves.empty()) return 0; // No moves available, it's a draw csae!!!!!!!!!!

    int best = maximizing ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

    for (const auto& m : moves) {
        board.update_board(m);

        int score;
        if (board.is_win(*mover)) { // هنا كأني  بقوله الفوز الافرب احسن تشجيع
            score = maximizing ? (WIN_SCORE - ply) : (ply - WIN_SCORE); // If maximizing player wins, 
        } else if (board.get_n_moves() == 9) {
            score = 0; // return 0 for a draw
        } else if (depth <= 1) {
            score = 0; // Search limit reached
        } else {
            score = minimax(board, depth - 1, ply + 1, !maximizing, alpha, beta);
        }

        board.undo_move(m);

        if (maximizing) {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        } else {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }
        if (beta <= alpha) break;
    }
    return best;
}

//🤣
// Entry point used by GameEngine

std::optional<bgf::Move<int>> NumericalMinimaxPlayer::choose_move() {
    const bgf::Board<int>* Realboard = get_board_ptr();
    if(!Realboard) return std::nullopt; // No board available


    std::unique_ptr<bgf::Board<int>> board = Realboard->clone(); // Create a copy of the board for simulation   بقول يا Realboard اعملي نسخة من نفسك

    if (!board) return std::nullopt; // Failed to clone the board

    int remaining_moves = 9 - board->get_n_moves(); // # remaining moves
    if (remaining_moves <= 0) return std::nullopt; // No moves left

    int depth = remaining_moves; // search to the end of the game (fast enough with alpha-beta + move ordering)

    std::vector<bgf::Move<int>> moves = ordered_moves(*board, symbol);
    if (moves.empty()) return std::nullopt;

    const int INF = std::numeric_limits<int>::max();
    int alpha = -INF , beta = INF;
    int best_score = -INF;
    std::optional<bgf::Move<int>> best_move;

    for (const auto& m : moves) {
        board->update_board(m);


        int score;
        if (board->is_win(*this)) score = WIN_SCORE; // If maximizing player wins, return WIN_SCORE
        else if (board->get_n_moves() == 9) score = 0; // Draw case
        else score = minimax(*board, depth - 1, 1, false, alpha, beta);

        board->undo_move(m);

        if (!best_move || score > best_score) {
            best_score = score;
            best_move = m;
        }
        alpha = std::max(alpha, best_score);
    }
    return best_move;
}