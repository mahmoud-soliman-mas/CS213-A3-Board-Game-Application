#include "MisereBoard.h"

MisereBoard::MisereBoard() : bgf::Board<char>(SIZE, SIZE, BLANK) {
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false; // Invalid move
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool MisereBoard::has_line(char s) const {
    for (int i = 0;i < SIZE;i++) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) || // Check rows
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) { // Check columns
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) || // Check main diagonal
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);   // Check anti-diagonal
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == SIZE * SIZE && !has_line('X') && !has_line('O');
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this);
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    
    std::vector<bgf::Move<char>> moves;
    moves.reserve(SIZE * SIZE - n_moves); // Reserve space for all possible moves
    for (int i = 0; i < SIZE;i++) {
        for (int j = 0; j < SIZE;j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;

}