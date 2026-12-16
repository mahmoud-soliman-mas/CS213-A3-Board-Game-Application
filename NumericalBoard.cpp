#include "NumericalBoard.h"

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();
    if (num < 1 || num > 9 || used_numbers[num]) {
        return false;
    }
    if (num%2 == n_moves%2) {
        return false;
    }
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = num;
    used_numbers[num] = true;
    ++n_moves;
    return true;
}
bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != num || num == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    used_numbers[num] = false;
    --n_moves;
    return true;
}
bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    if (n_moves % 2 != player.get_symbol() % 2) return false;

    auto line = [](int a, int b, int c) { return a && b && c && a + b + c == 15; };

    for (int i = 0; i < 3; ++i) {
        if (line(board[i][0], board[i][1], board[i][2])) return true;
        if (line(board[0][i], board[1][i], board[2][i])) return true;
    }
    return line(board[0][0], board[1][1], board[2][2]) ||
           line(board[0][2], board[1][1], board[2][0]);
}
bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;

    for (int num = 1; num <= 9; ++num) {
        if (num % 2 != symbol % 2 || used_numbers[num]) continue;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) moves.emplace_back(i, j, num);
            }
        }
    }
    return moves;
}


