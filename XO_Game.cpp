#include "XO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

XOBoard::XOBoard()                      // 34an da constructor ktbna : bgf::Board<char>(3, 3, BLANK) 34an y3ml board 3x3 w y3ml kol cells bl blank
    : bgf::Board<char>(3, 3, BLANK) { 
} 

bool XOBoard::update_board(const bgf::Move<char>& move) { // recieve a move object and update the board accordingly
    int x = move.get_x();                                 // return al x ally hktbha
    int y = move.get_y();                                 // return al y ally hktbha
    char sym = move.get_symbol();                         // return al symbol 

    if (!in_bounds(x, y) || board[x][y] != BLANK) {      // check if the move is valid (in bounds and cell is blank)
        return false;
    } 

    board[x][y] = sym;                                   // update the board with the player's symbol
    ++n_moves;                                           // increment the number of moves made
    return true;                                         // y3ml update ll board w y3ml return true 34an y2ol en al move valid
}

bool XOBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;                                        // by3ml undo ll move w by3ml return true 34an y2ol en al move valid
}

bool XOBoard::is_win(const bgf::Player<char>& player) const { // recives a player object and checks if that player has won the game by checking all possible winning conditions (rows, columns, diagonals)
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true; // return true 34an y2ol en al player da 3ml win
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s); // rest of winning conditions (diagonal wins)
}

bool XOBoard::is_draw(const bgf::Player<char>& player) const {    // fol al fol
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> XOBoard::clone() const {   // return unique_ptr mn no3 Board
    return std::make_unique<XOBoard>(*this);                 // make an object then a unique_ptr to it and return it
}                                                           // Creates an independent copy of the current XOBoard using its copy constructor and returns a unique_ptr.
                                                            // ex: = board->clone()

std::vector<bgf::Move<char>> XOBoard::get_valid_moves(char symbol) const { // IMPORTANT !!!!!!!!!!!
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
  
}

std::vector<std::vector<char>> XOBoard::get_display_matrix() const {
    std::vector<std::vector<char>> memory_board = board; 

    for(int i = 0; i <= 2; i++){
        for(int j =0; j <= 2; j++){
            if (board[i][j]=='X' || board[i][j]=='O')
            {
                memory_board[i][j]='?';
            }
        }
    }
    return memory_board;
}

// ==================== XOMinimaxPlayer ====================

XOMinimaxPlayer::XOMinimaxPlayer(std::string name, char symbol) : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char XOMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int XOMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const { // parameters: Board reference, depth of recursion, and a boolean true if it's the AI's turn, false if the opponent's
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}
 
std::optional<bgf::Move<char>> XOMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== XOConsoleUI ====================

XOConsoleUI::XOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOConsoleUI::setup_players() { // leh bgf::Player m4 player object 34an al function da bt3ml return ll array of 2 shared_ptr pointing to Player objects (human, random, or AI) w al player object da m4 hya al class ally hya bt3ml override ll choose_move() 34an kda 3mlna shared_ptr to bgf::Player<char> 34an y2dr y3ml polymorphism w y3ml override ll choose_move() ll subclasses (RandomPlayer, XOMinimaxPlayer)
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> XOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() // Omran (X) enter x and y (0 to 2):
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

      return bgf::Move<char>(x, y, player.get_symbol());
}