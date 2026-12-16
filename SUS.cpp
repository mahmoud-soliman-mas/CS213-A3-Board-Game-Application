#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== SUSBoard ====================

SUS_Board::SUS_Board()                      // 34an da constructor ktbna : bgf::Board<char>(3, 3, BLANK) 34an y3ml board 3x3 w y3ml kol cells bl blank
    : bgf::Board<char>(3, 3, BLANK) { 
}

int SUS_Board::score() const
{
    int counter=0;

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') counter++;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') counter++;
        }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') counter++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') counter++;

    return counter;
}

bool SUS_Board::update_board(const bgf::Move<char> &move)
{                                                         // recieve a move object and update the board accordingly
    int x = move.get_x();                                 // return al x ally hktbha
    int y = move.get_y();                                 // return al y ally hktbha
    char sym = move.get_symbol();                         // return al symbol 

    if (!in_bounds(x, y) || board[x][y] != BLANK) {      // check if the move is valid (in bounds and cell is blank)
        return false;
    } 

    
    int c=score(); 
    board[x][y] = sym;                                   // update the board with the player's symbol
    ++n_moves;                                          // increment the number of moves made
    if(sym=='S'){
        score_S += score()-c;
    }
    else if(sym=='U'){
        score_U += score()-c;
    }
    return true;                                         // y3ml update ll board w y3ml return true 34an y2ol en al move valid
}

bool SUS_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    int c=score();
    board[x][y] = BLANK;
    --n_moves;
    if(sym=='S'){
        score_S -= c-score();
    }
    else if(sym=='U'){
        score_U -= c-score();
    }
    return true;                                        // by3ml undo ll move w by3ml return true 34an y2ol en al move valid
}

bool SUS_Board::is_win(const bgf::Player<char>& player) const { // recives a player object and checks if that player has won the game by checking all possible winning conditions (rows, columns, diagonals)
   
    char sym = player.get_symbol();
    if(n_moves == 9){
        if(sym=='S'){
            return score_S > score_U;
        }
        else if(sym=='U'){
            return score_U > score_S;
        }
    }
    return false;
}

bool SUS_Board::is_draw(const bgf::Player<char>& player) const {    // fol al fol
    return n_moves == 9 && score_U==score_S;
}

bool SUS_Board::is_lose(const bgf::Player<char> &player) const
{
    char sym = player.get_symbol();
    if(n_moves == 9){
        if(sym=='S'){
            return score_S < score_U;
        }
        else if(sym=='U'){
            return score_U < score_S;
        }
    }
    return false;
}

std::unique_ptr<bgf::Board<char>> SUS_Board::clone() const {   // return unique_ptr mn no3 Board
    return std::make_unique<SUS_Board>(*this);                 // make an object then a unique_ptr to it and return it
}                                                           // Creates an independent copy of the current XOBoard using its copy constructor and returns a unique_ptr.
                                                            // ex: = board->clone()

std::vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const { // IMPORTANT !!!!!!!!!!!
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

// ==================== SUSMinimaxPlayer ====================
// ==================== SUSMinimaxPlayer ====================

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {

    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    // Base cases
    if (sim_board.is_win(self_probe)) return 10;
    if (sim_board.is_win(opp_probe)) return -10;
    if (sim_board.is_draw(self_probe)) return 0;

    // AI's turn
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {

            sim_board.update_board(move);

            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));

            sim_board.undo_move(move);
        }

        return best_score;
    }

    // Opponent's turn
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

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {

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
// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() { // leh bgf::Player m4 player object 34an al function da bt3ml return ll array of 2 shared_ptr pointing to Player objects (human, random, or AI) w al player object da m4 hya al class ally hya bt3ml override ll choose_move() 34an kda 3mlna shared_ptr to bgf::Player<char> 34an y2dr y3ml polymorphism w y3ml override ll choose_move() ll subclasses (RandomPlayer, XOMinimaxPlayer)
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player S", 'S'),
        create_player("Player U", 'U')
    }; 
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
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