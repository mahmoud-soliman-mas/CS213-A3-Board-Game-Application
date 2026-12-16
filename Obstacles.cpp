#include "Obstacles.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>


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
                    count++;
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

//=========================================================================================================================================//

//ConsoleUI

ObstaclesConsoleUI::ObstaclesConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<ObstaclesMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const int max_index = ObstaclesBoard::SIZE - 1;
    int x, y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to " << max_index << "): ";

    while (!(std::cin >> x >> y) || x < 0 || x > max_index || y < 0 || y > max_index) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and "
            << max_index << ": ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


//============================================================================================================================================================//

//Minimax
ObstaclesMinimaxPlayer::ObstaclesMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      me(name, symbol, bgf::PlayerType::AI),
      opponent("Opponent", (symbol == 'X') ? 'O' : 'X', bgf::PlayerType::HUMAN) {
}

int ObstaclesMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    const auto& cells = sim_board.get_board_matrix();
    int rows = sim_board.get_rows();
    int columns = sim_board.get_columns();
    int score = 0;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            int value = std::min(i, rows - 1 - i) + std::min(j, columns - 1 - j);

            if (cells[i][j] == me.get_symbol())            score += value;
            else if (cells[i][j] == opponent.get_symbol()) score -= value;
        }
    }
    return score;
}

int ObstaclesMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const {
    if (sim_board.is_win(me))       return WIN_SCORE - depth;
    if (sim_board.is_win(opponent)) return depth - WIN_SCORE;
    if (sim_board.is_draw(me))      return 0;

    if (depth == MAX_DEPTH) return evaluate(sim_board);

    if (is_my_turn) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(me.get_symbol())) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent.get_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> ObstaclesMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : sim_board->get_valid_moves(symbol)) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
