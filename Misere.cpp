#include "Misere.h"
#include <iostream>
#include <limits>
#include <string>
#include <algorithm>
#include <memory>
#include <vector>



MisereBoard::MisereBoard() : bgf::BoardGame<char>(SIZE, SIZE, BLANK) {
}

bool MisereBoard::Update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();

    if (!in_bounds(x , y) || board[y][x] != BLANK) {
        return false; // Invalid move
    }

    board[y][x] = move.get_symbol();
    ++n_moves;
    return true;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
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
                moves.emplace_back(j, i, symbol);
            }
        }
    }
    return moves;

}

//=========================================================//
//console.cpp

MisereConsoleUI::MisereConsoleUI() : bgf ::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        const std::string name = prompt_player_name(label);
        const bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<MisereMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2) - avoid making three in a row: ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
//==============================================================================//
//minimax.cpp

namespace {
    char opposite(char symbol) {
        return (symbol == 'X') ? 'O' : 'X';
    }
}

MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      self_probe(name, symbol, bgf::PlayerType::AI),
      opponent_probe("Opponent", opposite(symbol), bgf::PlayerType::HUMAN) {
}

int MisereMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    // Terminal states: whoever completed a line has lost.
    if (sim_board.is_lose(self_probe))     return depth - 10;
    if (sim_board.is_lose(opponent_probe)) return 10 - depth;
    if (sim_board.is_draw(self_probe))     return 0;

    const char mover = is_maximizing ? symbol : opponent_probe.get_symbol();
    int best_score = is_maximizing ? std::numeric_limits<int>::min()
                                   : std::numeric_limits<int>::max();

    for (const auto& move : sim_board.get_valid_moves(mover)) {
        sim_board.update_board(move);
        const int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);

        best_score = is_maximizing ? std::max(best_score, score)
                                   : std::min(best_score, score);
    }
    return best_score;
}

std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : sim_board->get_valid_moves(symbol)) {
        sim_board->update_board(move);
        const int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}
