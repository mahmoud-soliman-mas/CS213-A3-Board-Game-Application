#include "Game3.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== Game3_Board ====================

Game3_Board::Game3_Board()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool Game3_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves == total_moves) {
        return false;
    }

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool Game3_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
int Game3_Board::count_sequences(const std::vector<std::vector<char>>& grid, char symbol) {
static const int dr[4] = { 0, 1, 1, 1 }; 
static const int dc[4] = { 1, 0, 1, -1 };
int n = static_cast<int>(grid.size());
int count = 0;

for (int r = 0; r < n; ++r) {
    for (int c = 0; c < n; ++c) {
        for (int d = 0; d < 4; ++d) { 
            int end_r = r + 2 * dr[d];
            int end_c = c + 2 * dc[d];
            if (end_r < 0 || end_r >= n || end_c < 0 || end_c >= n) continue;
            if (grid[r][c] == symbol && grid[r + dr[d]][c + dc[d]] == symbol && grid[end_r][end_c] == symbol) {
                ++count;
                }
            }
        }
    }
    return count;
}

bool Game3_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves != total_moves) return false;

    char player_symbol = player.get_symbol();
    char opponent_symbol = 'X';
    if (player_symbol == 'X') {
        opponent_symbol = 'O';
    }

    int player_score = count_sequences(board, player_symbol);
    int opponent_score = count_sequences(board, opponent_symbol);
    return player_score > opponent_score;
}

bool Game3_Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != total_moves) return false;

    char player_symbol = player.get_symbol();
    char opponent_symbol = 'X';
    if (player_symbol == 'X') {
        opponent_symbol = 'O';
    }

    int player_score = count_sequences(board, player_symbol);
    int opponent_score = count_sequences(board, opponent_symbol);
    return player_score < opponent_score;
}

bool Game3_Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != total_moves) return false;

    char player_symbol = player.get_symbol();
    char opponent_symbol = 'X';
    if (player_symbol == 'X') {
        opponent_symbol = 'O';
    }

    int player_score = count_sequences(board, player_symbol);
    int opponent_score = count_sequences(board, opponent_symbol);
    return player_score == opponent_score;
}   
std::unique_ptr<bgf::Board<char>> Game3_Board::clone() const {
    return std::make_unique<Game3_Board>(*this);
}

std::vector<bgf::Move<char>> Game3_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves == total_moves) return moves; 

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
// ==================== Game3_MinimaxPlayer ====================

Game3_MinimaxPlayer::Game3_MinimaxPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      max_depth(depth) {
}

char Game3_MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Game3_MinimaxPlayer::evaluate(const bgf::Board<char>& b) const {
    const auto& grid = b.get_board_matrix();
    return Game3_Board::count_sequences(grid, this->symbol)
- Game3_Board::count_sequences(grid, opponent_symbol());
}

int Game3_MinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta,
                                 bool is_maximizing) const {
    if (depth == 0) return evaluate(sim_board);

    char to_play = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(to_play);
    if (moves.empty()) return evaluate(sim_board);

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth - 1, alpha, beta, false));
            sim_board.undo_move(move);
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;   
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth - 1, alpha, beta, true));
            sim_board.undo_move(move);
            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> Game3_MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, max_depth - 1, alpha, beta, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

// ==================== Game3_ConsoleUI ====================

Game3_ConsoleUI::Game3_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Game3_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Game3_MinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> Game3_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
