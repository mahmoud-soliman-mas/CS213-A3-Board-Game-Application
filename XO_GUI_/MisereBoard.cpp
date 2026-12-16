#include "MisereBoard.h"

MisereBoard::MisereBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {}

bool MisereBoard::has_line(char s) const {
    for (int i = 0; i < SIZE; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true; // row
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true; // column
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;     // diagonal
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;     // anti-diagonal
    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    if (!in_bounds(x, y)) return false;
    if (board[x][y] != BLANK) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    if (!in_bounds(x, y)) return false;
    if (board[x][y] != move.get_symbol()) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// Nobody "wins" by making a line in Misere; the opponent wins through is_lose().
bool MisereBoard::is_win(const bgf::Player<char>&) const {
    return false;
}

// The player who completed three in a row loses.
bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>&) const {
    if (has_line('X') || has_line('O')) return false;
    for (const auto& row : board)
        for (char c : row)
            if (c == BLANK) return false;
    return true;
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < SIZE; ++i)
        for (int j = 0; j < SIZE; ++j)
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
    return moves;
}