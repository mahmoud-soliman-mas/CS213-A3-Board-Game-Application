#include "ObstaclesBoard.h"
#include <algorithm>

ObstaclesBoard::ObstaclesBoard()
    : bgf::Board<char>(SIZE, SIZE, BLANK) {
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (sym == BLANK || sym == OBSTACLE) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    std::vector<Cell> added;
    if (spawn_enabled && n_moves % 2 == 0 && !has_line(sym)) {
        added = add_random_obstacles(OBSTACLES_PER_ROUND);
    }
    obstacle_history.push_back(std::move(added));
    return true;
}

bool ObstaclesBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] == OBSTACLE) {
        return false;
    }

    if (!obstacle_history.empty()) {
        for (const Cell& c : obstacle_history.back()) {
            board[c.first][c.second] = BLANK;
        }
        obstacle_history.pop_back();
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool ObstaclesBoard::has_line(char s) const {
    static const int dx[4] = { 0, 1, 1, 1 };
    static const int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != s) continue;

            for (int d = 0; d < 4; ++d) {
                int count = 1;
                int x = i + dx[d];
                int y = j + dy[d];
                while (in_bounds(x, y) && board[x][y] == s) {
                    ++count;
                    x += dx[d];
                    y += dy[d];
                }
                if (count >= WIN_LENGTH) return true;
            }
        }
    }
    return false;
}

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    return count_empty_cells() == 0 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> ObstaclesBoard::clone() const {
    auto copy = std::make_unique<ObstaclesBoard>(*this);
    copy->spawn_enabled = false;
    return copy;
}

std::vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(count_empty_cells());

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

int ObstaclesBoard::count_empty_cells() const {
    int count = 0;
    for (const auto& row : board)
        count += static_cast<int>(std::count(row.begin(), row.end(), BLANK));
    return count;
}

int ObstaclesBoard::count_obstacles() const {
    int count = 0;
    for (const auto& row : board)
        count += static_cast<int>(std::count(row.begin(), row.end(), OBSTACLE));
    return count;
}

std::vector<ObstaclesBoard::Cell> ObstaclesBoard::add_random_obstacles(int count) {
    std::vector<Cell> empty_cells;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) empty_cells.emplace_back(i, j);
        }
    }

    std::shuffle(empty_cells.begin(), empty_cells.end(), rng);

    int to_add = std::min(count, static_cast<int>(empty_cells.size()));
    empty_cells.resize(to_add);

    for (const Cell& c : empty_cells) {
        board[c.first][c.second] = OBSTACLE;
    }
    return empty_cells;
}
