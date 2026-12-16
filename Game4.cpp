#include "Game4.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

// ==================== Game4_Board ====================

std::unordered_set<std::string> Game4_Board::words;

Game4_Board::Game4_Board()
    : bgf::Board<char>(3, 3, BLANK) {
    if (words.empty()) {
        load_dictionary();
    }
}

void Game4_Board::load_dictionary() {
    std::ifstream file("dic.txt");
    std::string line;
    while (file >> line) {
        if (line.size() != 3) continue;
        for (char& ch : line) {
            ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
        }
        words.insert(line);
    }
}

bool Game4_Board::dictionary_loaded() const {
    return !words.empty();
}

bool Game4_Board::is_word(char a, char b, char c) {
    std::string text;
    text.push_back(a);
    text.push_back(b);
    text.push_back(c);
    return words.count(text) > 0;
}

bool Game4_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (letter < 'A' || letter > 'Z') {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool Game4_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Game4_Board::board_has_word() const {
    for (int i = 0; i < 3; ++i) {
        if (is_word(board[i][0], board[i][1], board[i][2])) return true;
        if (is_word(board[0][i], board[1][i], board[2][i])) return true;
    }
    if (is_word(board[0][0], board[1][1], board[2][2])) return true;
    if (is_word(board[0][2], board[1][1], board[2][0])) return true;
    return false;
}

bool Game4_Board::is_win(const bgf::Player<char>& player) const {
    return board_has_word();
}

bool Game4_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == total_moves && !board_has_word();
}

std::unique_ptr<bgf::Board<char>> Game4_Board::clone() const {
    return std::make_unique<Game4_Board>(*this);
}

std::vector<bgf::Move<char>> Game4_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}

// ==================== Game4_MinimaxPlayer ====================

Game4_MinimaxPlayer::Game4_MinimaxPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI),
      max_depth(depth) {
}

int Game4_MinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta,
                                 bool is_maximizing) const {
    if (depth == 0) {
        return 0;
    }

    bgf::Player<char> probe("probe", 'X', bgf::PlayerType::HUMAN);
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(this->symbol);
    if (moves.empty()) {
        return 0;
    }

    if (is_maximizing) {
        int best_score = -1000;
        for (const auto& move : moves) {
            sim_board.update_board(move);

            int score = 0;
            if (sim_board.is_win(probe)) {
                score = 10 + depth;
            }
            else {
                score = minimax(sim_board, depth - 1, alpha, beta, false);
            }
            sim_board.undo_move(move);

            if (score > best_score) {
                best_score = score;
            }
            if (best_score > alpha) {
                alpha = best_score;
            }
            if (beta <= alpha) {
                break;
            }
        }
        return best_score;
    }
    else {
        int best_score = 1000;
        for (const auto& move : moves) {
            sim_board.update_board(move);

            int score = 0;
            if (sim_board.is_win(probe)) {
                score = -(10 + depth);
            }
            else {
                score = minimax(sim_board, depth - 1, alpha, beta, true);
            }
            sim_board.undo_move(move);

            if (score < best_score) {
                best_score = score;
            }
            if (best_score < beta) {
                beta = best_score;
            }
            if (beta <= alpha) {
                break;
            }
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> Game4_MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    bgf::Player<char> probe("probe", 'X', bgf::PlayerType::HUMAN);
    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    int alpha = -1000;
    int beta = 1000;

    for (const auto& move : candidates) {
        sim_board->update_board(move);

        int score = 0;
        if (sim_board->is_win(probe)) {
            score = 10 + max_depth;
        }
        else {
            score = minimax(*sim_board, max_depth - 1, alpha, beta, false);
        }
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
        if (best_score > alpha) {
            alpha = best_score;
        }
    }

    return best_move;
}

// ==================== Game4_ConsoleUI ====================

Game4_ConsoleUI::Game4_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Game4_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Game4_MinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", 'X'),
        create_player("Player 2", 'O')
    };
}

std::optional<bgf::Move<char>> Game4_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name()
        << ", enter row, column (0 to 2) and a letter: ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2
        || !std::isalpha(static_cast<unsigned char>(letter))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row, column (0 to 2) and a letter, like: 1 1 A : ";
    }

    letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    return bgf::Move<char>(x, y, letter);
}