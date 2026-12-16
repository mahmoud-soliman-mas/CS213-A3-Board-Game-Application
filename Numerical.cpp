#include "Numerical.h"

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <utility>


NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();
    if (num < 1 || num > 9 || used_numbers[num]) {
        return false;
    }
    if (num%2 == n_moves%2) {
        return false;
    }
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    board[x][y] = num;
    used_numbers[num] = true;
    ++n_moves;
    return true;
}
bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != num || num == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    used_numbers[num] = false;
    --n_moves;
    return true;
}
bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    if (n_moves % 2 != player.get_symbol() % 2) return false;

    auto line = [](int a, int b, int c) { return a && b && c && a + b + c == 15; };

    for (int i = 0; i < 3; ++i) {
        if (line(board[i][0], board[i][1], board[i][2])) return true;
        if (line(board[0][i], board[1][i], board[2][i])) return true;
    }
    return line(board[0][0], board[1][1], board[2][2]) ||
           line(board[0][2], board[1][1], board[2][0]);
}
bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;

    for (int num = 1; num <= 9; ++num) {
        if (num % 2 != symbol % 2 || used_numbers[num]) continue;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) moves.emplace_back(i, j, num);
            }
        }
    }
    return moves;
}
//==========================================================================================================//
//Console.h

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

// Board display

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    const int rows = static_cast<int>(matrix.size());
    const int cols = static_cast<int>(matrix[0].size());
    const std::string separator = "    " + std::string(4 * cols + 1, '-');

    std::cout << "\n     ";
    for (int j = 0; j < cols; ++j) std::cout << " " << j << "  ";
    std::cout << "\n" << separator << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << "  " << i << " |";
        for (int j = 0; j < cols; ++j) {
            std::string cell = (matrix[i][j] == 0) ? "." : std::to_string(matrix[i][j]);
            std::cout << " " << cell << " |";
        }
        std::cout << "\n" << separator << "\n";
    }
    std::cout << std::endl;
}

// Player setup
std::shared_ptr<bgf::Player<int>> NumericalConsoleUI::Create_player(const std::string& name, int symbol, bgf::PlayerType type) {
switch (type) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
    case bgf::PlayerType::AI:
        return std::make_shared<NumericalMinimaxPlayer>(name, symbol);
    default:
        return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
    }
}

std::array<std::shared_ptr<bgf::Player<int>> , 2> NumericalConsoleUI::setup_players() {
    display_message("Numerical Tic-Tac-Toe");
    display_message("Player 1 uses ODD numbers (1,3,5,7,9). Player 2 uses EVEN numbers (2,4,6,8).");

    display_message("Complete a row, column, or diagonal that adds up to 15 to win!");


    std::string name1 = prompt_player_name("Player 1 (odd)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    
    
    std::string name2 = prompt_player_name("Player 2 (even)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");


    return {Create_player(name1, 1, type1), Create_player(name2, 2, type2)};
}




// Human movie input
std::vector<int> NumericalConsoleUI::Available_numbers(const bgf::Player<int>& player) {
    std::array<bool, 10>  used{};
    if (const bgf::Board<int>* board = player.get_board_ptr()) {
        for (const auto& row : board->get_board_matrix()) {
            for (int v : row) {
                if (v != 0) used[v] = true;
            }
        }
    }


    std::vector<int> result;
    for(int n = 1;n <=9 ;n++) {
        if (n % 2 == player.get_symbol() % 2 && !used[n]) {
            result.push_back(n);
        }
    }
    return result;
}


int NumericalConsoleUI::read_int(const std::string& prompt, int lo, int hi) const {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (value >= lo && value <= hi) return value;
            std::cout << "Please enter a value between " << lo << " and " << hi << ".\n";
        }
        else {
            if (std::cin.eof()) std::exit(0); // input closed: avoid an infinite loop
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Numbers only.\n";
        }
    }
}


std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    std::vector<int> Available = Available_numbers(player);
    if (Available.empty()) return std::nullopt;

    std::cout << player.get_name() << "'s turn. Available numbers: ";
    for (int n : Available) std::cout << n << " ";
    std::cout << "\n";

    // 1) choose a number
    int number;
    while(true) {
        number = read_int("Choose a number: ", 1, 9);
        if (std::find(Available.begin(), Available.end(), number) != Available.end()) break;
        std::cout << "Invalid choice. Please choose an available number from Avaiilable list.\n";
    }

    // 2) choose a position(cell)
     const bgf::Board<int>* board = player.get_board_ptr();
    int row, col;
    while (true) {
        row = read_int("Row (0-2): ", 0, 2);
        col = read_int("Column (0-2): ", 0, 2);
        if (!board || board->get_cell(row, col) == 0) break;
        std::cout << "That cell is already taken. Choose another one.\n";
    }
    return bgf::Move<int>(row, col, number);
}
//===========================================================================================================//
//Minimax.cpp

NumericalMinimaxPlayer::NumericalMinimaxPlayer(std::string name, int symbol)
    : bgf::Player<int>(name , symbol , bgf::PlayerType::AI),
      opponent("Opponent" , (symbol % 2 == 1) ? 2 : 1 , bgf::PlayerType::AI) {}



// Move ordering

std::vector<bgf::Move<int>> NumericalMinimaxPlayer::ordered_moves(bgf::Board<int>& board, int side) const {
    const bgf::Player<int>& current_player = (side % 2 == symbol % 2) ? static_cast<const bgf::Player<int>&> (*this) : opponent;

    std::vector<std::pair<int , bgf::Move<int>>> scored;
    for (const auto& m : board.get_valid_moves(side)) {
        int score = 0;

        if (board.update_board(m)) {
            if (board.is_win(current_player)) score += 1000; // immediate win
            board.undo_move(m);                              // always restore the board
        }
        if (m.get_x() == 1 && m.get_y() == 1) score += 3;                        // center
        else if (m.get_x() % 2 == 0 && m.get_y() % 2 == 0) score += 2;            // corner
        if (m.get_symbol() == 5) score += 1;                                      // 5 is in the most lines

        scored.emplace_back(score, m);   
    }

    std::stable_sort(scored.begin(), scored.end() , [](const auto& a, const auto& b) {return a.first > b.first; });
    std::vector<bgf::Move<int>> result;
    for (auto& p : scored) result.push_back(p.second);
    return result;
}


// Minimax with alpha-beta.
// maximizing لو  true  -> it's the AI's turn to move in this position   حسب ال implementation 
// maximizing لو  false -> it's the opponent's turn to move  

int NumericalMinimaxPlayer::minimax(bgf::Board<int>& board, int depth, int ply, bool maximizing , int alpha , int beta) {
    const bgf::Player<int>* mover = maximizing ? this : &opponent;

    std::vector<bgf::Move<int>> moves = ordered_moves(board, mover->get_symbol());
    if (moves.empty()) return 0; // No moves available, it's a draw csae!!!!!!!!!!

    int best = maximizing ? std::numeric_limits<int>::min() : std::numeric_limits<int>::max();

    for (const auto& m : moves) {
        board.update_board(m);

        int score;
        if (board.is_win(*mover)) { // هنا كأني  بقوله الفوز الافرب احسن تشجيع
            score = maximizing ? (WIN_SCORE - ply) : (ply - WIN_SCORE); // If maximizing player wins, 
        } else if (board.get_n_moves() == 9) {
            score = 0; // return 0 for a draw
        } else if (depth <= 1) {
            score = 0; // Search limit reached
        } else {
            score = minimax(board, depth - 1, ply + 1, !maximizing, alpha, beta);
        }

        board.undo_move(m);

        if (maximizing) {
            best = std::max(best, score);
            alpha = std::max(alpha, best);
        } else {
            best = std::min(best, score);
            beta = std::min(beta, best);
        }
        if (beta <= alpha) break;
    }
    return best;
}

// Entry point used by GameEngine

std::optional<bgf::Move<int>> NumericalMinimaxPlayer::choose_move() {
    const bgf::Board<int>* Realboard = get_board_ptr();
    if(!Realboard) return std::nullopt; // No board available


    std::unique_ptr<bgf::Board<int>> board = Realboard->clone(); // Create a copy of the board for simulation   بقول يا Realboard اعملي نسخة من نفسك

    if (!board) return std::nullopt; // Failed to clone the board

    int remaining_moves = 9 - board->get_n_moves(); // # remaining moves
    if (remaining_moves <= 0) return std::nullopt; // No moves left

    int depth = remaining_moves; // search to the end of the game (fast enough with alpha-beta + move ordering)

    std::vector<bgf::Move<int>> moves = ordered_moves(*board, symbol);
    if (moves.empty()) return std::nullopt;

    const int INF = std::numeric_limits<int>::max();
    int alpha = -INF , beta = INF;
    int best_score = -INF;
    std::optional<bgf::Move<int>> best_move;

    for (const auto& m : moves) {
        board->update_board(m);


        int score;
        if (board->is_win(*this)) score = WIN_SCORE; // If maximizing player wins, return WIN_SCORE
        else if (board->get_n_moves() == 9) score = 0; // Draw case
        else score = minimax(*board, depth - 1, 1, false, alpha, beta);

        board->undo_move(m);

        if (!best_move || score > best_score) {
            best_score = score;
            best_move = m;
        }
        alpha = std::max(alpha, best_score);
    }
    return best_move;
}
