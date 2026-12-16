#include "Pyramid.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <memory>
#include <utility>

// ============== Board ===============

Pyramid_Board::Pyramid_Board() : bgf::Board<char>(3, 5, ' ') {
    // Mark the cells that are outside the pyramid


    // Top row: only the middle cell (col 2) is playable
    board[0][0] = INVALID; board[0][1] = INVALID;
    board[0][3] = INVALID; board[0][4] = INVALID;

    // Middle row: cols 1..3 are playable
    board[1][0] = INVALID; board[1][4] = INVALID;

    // Bottom row: all 5 cells are playable
}

bool Pyramid_Board::is_playable(int x, int y) const {
    return in_bounds(x, y) && board[x][y] != INVALID;
}

bool Pyramid_Board::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char sym = move.get_symbol();

    // Must be inside the pyramid
    if (!is_playable(x, y)) return false;

    // Must be an empty square
    if (board[x][y] != BLANK) return false;

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool Pyramid_Board::undo_move(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();

    if (!is_playable(x, y)) return false;
    if (board[x][y] != move.get_symbol()) return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Pyramid_Board::is_win(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();

    // right, down, down-right, down-left
    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                bool all_match = true;

                for (int k = 0; k < 3; ++k) {
                    const int x = i + k * dx[d];
                    const int y = j + k * dy[d];

                    // INVALID cells never equal a player's symbol,
                    // so lines leaving the pyramid fail automatically
                    if (!in_bounds(x, y) || board[x][y] != s) {
                        all_match = false;
                        break;
                    }
                }

                if (all_match) return true;
            }
        }
    }

    return false;
}

bool Pyramid_Board::is_draw(const bgf::Player<char>& player) const {
    return n_moves == TOTAL_CELLS && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Pyramid_Board::clone() const {
    return std::make_unique<Pyramid_Board>(*this);
}

std::vector<bgf::Move<char>> Pyramid_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }

    return moves;
}

std::vector<std::vector<char>> Pyramid_Board::get_display_matrix() const {
    return board;
}


// ============= Console UI =================

Pyramid_ConsolUI::Pyramid_ConsolUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Pyramid_ConsolUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

            case bgf::PlayerType::AI:
                return std::make_shared<Pyramid_MinMaxPlayer>(name, symbol);

            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(
                    name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Pyramid_ConsolUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter your move (row 0-2, col 0-4): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 2 ||
           y < 0 || y > 4)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2) and column (0-4): ";
    }

    // Cells outside the pyramid or already taken are rejected by update_board()
    return bgf::Move<char>(x, y, player.get_symbol());
}


// =============== MinMaxPlayer =================

Pyramid_MinMaxPlayer::Pyramid_MinMaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI)
{}

char Pyramid_MinMaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Pyramid_MinMaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing,
    int alpha,
    int beta) const
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // Terminal states (prefer faster wins / slower losses)
    if (sim_board.is_win(self_probe))
        return 100 - depth;

    if (sim_board.is_win(opp_probe))
        return depth - 100;

    const char current_symbol = is_maximizing ? this->symbol : opponent_symbol();

    auto moves = sim_board.get_valid_moves(current_symbol);

    // Board is full and nobody won -> draw
    if (moves.empty())
        return 0;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            if (!sim_board.update_board(move))
                continue;

            int score = minimax(sim_board, depth + 1, false, alpha, beta);

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : moves)
        {
            if (!sim_board.update_board(move))
                continue;

            int score = minimax(sim_board, depth + 1, true, alpha, beta);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>> Pyramid_MinMaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();

    if (!sim_board)
        return std::nullopt;

    const auto candidates = sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates)
    {
        if (!sim_board->update_board(move))
            continue;

        const int score = minimax(
            *sim_board,
            1,
            false,
            std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max()
        );

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}