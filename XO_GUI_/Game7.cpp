#include "Game7.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <vector>
#ifndef GAME7_GUI
#include <iostream>
#endif
#include <limits>
#include <utility>
#include <memory>
// ============== Board ===============

Game7_Board::Game7_Board():bgf::Board<char> (4, 4, ' ') {
    // Default characters at the beginning
    board[0][0] = 'O'; board[0][2] = 'O'; board[3][1] = 'O'; board[3][3] = 'O';
    board[0][1] = 'X'; board[0][3] = 'X'; board[3][0] = 'X'; board[3][2] = 'X';
}

bool Game7_Board::update_board(const bgf::Move<char> &move) {
    // Take the two end points
    const int to_x = move.get_x();
    const int to_y = move.get_y();
    const char sym = move.get_symbol();

    // Verify that it is not the first move default constructor
    // which doesn't have an origin poiny
    if (!move.has_origin()) return false;

    // Take the origin point
    const auto origin = move.get_origin();
    int from_x = origin->first;
    int from_y = origin->second;

    // Ensure that both points are inside the grid
    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;

    // Ensure from the beginning is the same X or O
    if (board[from_x][from_y] != sym) return false;

    // Ensure that the destination cell is empty
    if (board[to_x][to_y] != BLANK) return false;

    // Ensure that the move just one cell not more
    if (std::abs(from_x - to_x) + std::abs(from_y - to_y) != 1)   // the opposite of the corequist constraint in OR & DS
        return false ;

    // assign the cells
    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = sym;

    // update the counter of successful moves
    ++n_moves;
    return true;
}

bool Game7_Board::undo_move(const bgf::Move<char> &move) {
    // Take the two new beginning points
    const int from_x = move.get_x();
    const int from_y = move.get_y();
    const char sym = move.get_symbol();

    // Verify that it is not the first move default constructor
    // which doesn't have an origin poiny
    if (!move.has_origin()) return false;

    // old original = new destination
    const auto origin = move.get_origin();
    int to_x = origin->first;
    int to_y = origin->second;

    // Ensure that both points are inside the grid
    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;

    // Ensure from the beginning is the same X or O
    if (board[from_x][from_y] != sym) return false;

    // Ensure that the destination cell is empty
    if (board[to_x][to_y] != BLANK) return false;

    // assign the cells
    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = sym;

    // update the counter of successful moves
    --n_moves;
    return true;
}

// ---------------- Win condition: 3 in a row (horizontal, vertical, diagonal) ----------------

bool Game7_Board::is_win(const bgf::Player<char> &player) const {
    const char s = player.get_symbol();

    // right, down, down-right, down-left
    static const int dx[] = {0, 1, 1, 1};
    static const int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                int k = 0;
                for (; k < 3; ++k) {
                    const int x = i + k * dx[d];
                    const int y = j + k * dy[d];
                    if (!in_bounds(x, y) || board[x][y] != s) break;
                }
                if (k == 3) return true;
            }
        }
    }
    return false;
}

// No draw senario in the game but mus tmake definition
bool Game7_Board::is_draw(const bgf::Player<char> &player) const{return false;}


std::unique_ptr<bgf::Board<char>> Game7_Board::clone() const {
    return std::make_unique<Game7_Board>(*this);

}

std::vector<bgf::Move<char>>Game7_Board::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves; // valid moves array

    // Up, Down, Left, Right
    const int dx[] = {-1, 1, 0, 0};
    const int dy[] = {0, 0, -1, 1};

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {

            // Find the current player's pieces
            if (board[i][j] != symbol)
                continue;

            // Check the four neighboring squares
            for (int k = 0; k < 4; ++k) {
                int new_x = i + dx[k];
                int new_y = j + dy[k];

                if (in_bounds(new_x, new_y) &&
                    board[new_x][new_y] == BLANK) {

                    moves.emplace_back(
                        new_x, new_y, symbol, i, j);
                    // new_x, new_y -> for the new position
                    // i, j the origin points
                }
            }
        }
    }

    return moves;
}

std::vector<std::vector<char>> Game7_Board::get_display_matrix() const {
    return board;
    // return the current board
    // ex. the initial board just the first and the last rows are full
}



#ifndef GAME7_GUI   // console UI is only built for the console project
// ============= Console UI =================

Game7_ConsolUI::Game7_ConsolUI():bgf::ConsoleUI<char>(4) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Game7_ConsolUI::setup_players()
{
    auto create_player = [this](const std::string& label, char symbol)
    -> std::shared_ptr<bgf::Player<char>> {
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        case bgf::PlayerType::AI:
            return std::make_shared<Game7_MinMaxPlayer>(name, symbol);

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


std::optional<bgf::Move<char>> Game7_ConsolUI::get_human_move(const bgf::Player<char>& player)
{
    int from_x, from_y; // begin point
    int x, y;   // end point

    std::cout << "\n" << player.get_name()<< " (" << player.get_symbol()
              << "), enter the beginning piece position (row, col): ";

    while (!(std::cin >> from_x >> from_y) ||
           from_x < 0 || from_x > 3 ||
           from_y < 0 || from_y > 3)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column between 0 and 3: ";
    }

    std::cout << "Enter the destination position (row, col): ";

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 3 ||
           y < 0 || y > 3)
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column between 0 and 3: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol(), from_x, from_y);
}
#endif // GAME7_GUI



// =============== MinMaxPlayer =================

Game7_MinMaxPlayer::Game7_MinMaxPlayer(
    std::string name, char symbol)
    : bgf::Player<char>(
          std::move(name), symbol, bgf::PlayerType::AI)
{}

char Game7_MinMaxPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Game7_MinMaxPlayer::evaluate_board(
    const bgf::Board<char>& sim_board) const
{
    const auto& board = sim_board.get_board_matrix();

    const int rows = static_cast<int>(board.size());
    const int columns = static_cast<int>(board[0].size());

    const char me = this->symbol;
    const char opponent = opponent_symbol();

    int score = 0;

    const int dx[] = {0, 1, 1, 1};
    const int dy[] = {1, 0, 1, -1};

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            for (int d = 0; d < 4; ++d)
            {
                int my_count = 0;
                int opponent_count = 0;
                int empty_count = 0;
                bool valid = true;

                for (int k = 0; k < 3; ++k)
                {
                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (x < 0 || x >= rows ||
                        y < 0 || y >= columns)
                    {
                        valid = false;
                        break;
                    }

                    if (board[x][y] == me)
                        ++my_count;
                    else if (board[x][y] == opponent)
                        ++opponent_count;
                    else
                        ++empty_count;
                }

                if (!valid || (my_count > 0 && opponent_count > 0))
                    continue;

                if (my_count == 2 && empty_count == 1)
                    score += 10;
                else if (my_count == 1 && empty_count == 2)
                    score += 2;

                if (opponent_count == 2 && empty_count == 1)
                    score -= 10;
                else if (opponent_count == 1 && empty_count == 2)
                    score -= 2;
            }
        }
    }

    return score;
}

int Game7_MinMaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing,
    int alpha,
    int beta) const
{
    const int MAX_DEPTH = 6; // keeps the GUI responsive

    bgf::Player<char> self_probe(
        this->name, this->symbol, bgf::PlayerType::AI);

    bgf::Player<char> opp_probe(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe))
        return 100 - depth;

    if (sim_board.is_win(opp_probe))
        return depth - 100;

    if (depth >= MAX_DEPTH)
        return evaluate_board(sim_board);

    const char current_symbol =
        is_maximizing ? this->symbol : opponent_symbol();

    auto moves = sim_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return is_maximizing ? -100 + depth : 100 - depth;

    if (is_maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            if (!sim_board.update_board(move))
                continue;

            int score = minimax(
                sim_board, depth + 1, false, alpha, beta);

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

            int score = minimax(
                sim_board, depth + 1, true, alpha, beta);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>>
Game7_MinMaxPlayer::choose_move()
{
    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board =
        board->clone();

    if (!sim_board)
        return std::nullopt;

    const auto candidates =
        sim_board->get_valid_moves(this->symbol);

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


// ============= Player factory (used by the GUI) =============

std::shared_ptr<bgf::Player<char>> make_game7_player(
    bgf::PlayerType type, const std::string& name, char symbol)
{
    switch (type) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

    case bgf::PlayerType::AI:
        return std::make_shared<Game7_MinMaxPlayer>(name, symbol);

    case bgf::PlayerType::HUMAN:
    default:
        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    }
}