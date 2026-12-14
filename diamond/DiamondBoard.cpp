#include "DiamondBoard.h"
#include <algorithm>
#include <cstdlib>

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