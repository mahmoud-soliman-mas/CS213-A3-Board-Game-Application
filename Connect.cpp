#include "Connect.h"

#include <algorithm>
#include <limits>
#include <utility>

Connect::Connect() : bgf::Board<char>(6, 7, BLANK) {}

bool Connect::update_board(const bgf::Move<char>& move) { // recieve a move object and update the board accordingly
    int y = move.get_y();                                 // return al y ally hktbha
    char sym = move.get_symbol();                         // return al symbol 

    if (!in_bounds(0, y)) {      
        return false;
    } 

    for (int x=5 ; x>=0; --x) {
        if (board[x][y] == BLANK) {
            board[x][y] = sym;                                   // update the board with the player's symbol
            ++n_moves;                                           // increment the number of moves made
            return true;                                         // y3ml update ll board w y3ml return true 34an y2ol en al move valid
        }
    }                                          // increment the number of moves made
    return false;                                         // y3ml update ll board w y3ml return true 34an y2ol en al move valid
}

bool Connect::undo_move(const bgf::Move<char>& move) {
    int y = move.get_y();

    if (!in_bounds(0, y)) {
        return false;
    }

    for (int x = 0; x < rows; ++x) {
        if (board[x][y] != BLANK) {
            board[x][y] = BLANK;
            --n_moves;
            return true;
        }
    }

    return false;
}

bool Connect::is_win(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {

            if (j + 3 < columns &&
                board[i][j] == s &&
                board[i][j+1] == s &&
                board[i][j+2] == s &&
                board[i][j+3] == s)
                return true;

            if (i + 3 < rows &&
                board[i][j] == s &&
                board[i+1][j] == s &&
                board[i+2][j] == s &&
                board[i+3][j] == s)
                return true;

            if (i + 3 < rows && j + 3 < columns &&
                board[i][j] == s &&
                board[i+1][j+1] == s &&
                board[i+2][j+2] == s &&
                board[i+3][j+3] == s)
                return true;

            if (i - 3 >= 0 && j + 3 < columns &&
                board[i][j] == s &&
                board[i-1][j+1] == s &&
                board[i-2][j+2] == s &&
                board[i-3][j+3] == s)
                return true;
        }
    }

    return false;
}

bool Connect::is_draw(const bgf::Player<char>& player) const {    // fol al fol
    return n_moves == 42 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> Connect::clone() const {   // return unique_ptr mn no3 Board
    return std::make_unique<Connect>(*this);                 // make an object then a unique_ptr to it and return it
}                                                           // Creates an independent copy of the current Connect using its copy constructor and returns a unique_ptr.
                                                            // ex: = board->clone()

std::vector<bgf::Move<char>> Connect::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(columns);

    for (int j = 0; j < columns; ++j) {
        for (int i = rows - 1; i >= 0; --i) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
                break;
            }
        }
    }

    return moves;
}

// ==================== ConnectMinimaxPlayer ====================


// ==================== ConnectMinimaxPlayer ====================

ConnectMinimaxPlayer::ConnectMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char ConnectMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

// ==================== Evaluation ====================

int ConnectMinimaxPlayer::evaluate(const bgf::Board<char>& board) const {

    int score = 0;

    char self = this->symbol;
    char opp = opponent_symbol();

    int rows = board.get_rows();
    int cols = board.get_columns();

    // Prefer the center column
    for (int i = 0; i < rows; ++i) {
        if (board.get_cell(i, cols / 2) == self)
            score += 3;

        else if (board.get_cell(i, cols / 2) == opp)
            score -= 3;
    }

    // Evaluate every possible group of four cells
    int directions[4][2] = {
        {0, 1},   // Horizontal
        {1, 0},   // Vertical
        {1, 1},   // Diagonal down-right
        {-1, 1}   // Diagonal up-right
    };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {

            for (const auto& dir : directions) {

                int dx = dir[0];
                int dy = dir[1];

                if (!board.in_bounds(i + 3 * dx, j + 3 * dy))
                    continue;

                int self_count = 0;
                int opp_count = 0;
                int empty_count = 0;

                for (int k = 0; k < 4; ++k) {

                    char cell = board.get_cell(
                        i + k * dx,
                        j + k * dy
                    );

                    if (cell == self)
                        ++self_count;

                    else if (cell == opp)
                        ++opp_count;

                    else
                        ++empty_count;
                }

                // Encourage AI's winning opportunities
                if (self_count == 3 && empty_count == 1)
                    score += 50;

                else if (self_count == 2 && empty_count == 2)
                    score += 10;

                // Prevent opponent's winning opportunities
                if (opp_count == 3 && empty_count == 1)
                    score -= 60;

                else if (opp_count == 2 && empty_count == 2)
                    score -= 10;
            }
        }
    }

    return score;
}

// ==================== Minimax ====================

int ConnectMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing,
    int alpha,
    int beta) const {

    bgf::Player<char> self_probe(
        this->name, this->symbol, bgf::PlayerType::AI
    );

    bgf::Player<char> opp_probe(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN
    );

    // Base cases
    if (sim_board.is_win(self_probe))
        return WIN_SCORE + depth;

    if (sim_board.is_win(opp_probe))
        return -WIN_SCORE - depth;

    if (sim_board.is_draw(self_probe))
        return 0;

    // Stop searching at the depth limit
    if (depth <= 0)
        return evaluate(sim_board);

    if (is_maximizing) {

        int best_score = std::numeric_limits<int>::min();

        for (const auto& move :
             sim_board.get_valid_moves(this->symbol)) {

            if (!sim_board.update_board(move))
                continue;

            int score = minimax(
                sim_board, depth - 1, false, alpha, beta
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);

            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }

    else {

        int best_score = std::numeric_limits<int>::max();

        for (const auto& move :
             sim_board.get_valid_moves(opponent_symbol())) {

            if (!sim_board.update_board(move))
                continue;

            int score = minimax(
                sim_board, depth - 1, true, alpha, beta
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);

            beta = std::min(beta, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }
}

// ==================== Choose Move ====================

std::optional<bgf::Move<char>>
ConnectMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board)
        return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();

    if (!sim_board)
        return std::nullopt;

    auto candidates = sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
        return std::nullopt;

    // Try center columns first
    int center = sim_board->get_columns() / 2;

    std::stable_sort(
        candidates.begin(),
        candidates.end(),
        [center](const auto& a, const auto& b) {
            int da = a.get_y() - center;
            int db = b.get_y() - center;

            return da * da < db * db;
        }
    );

    int best_score = std::numeric_limits<int>::min();

    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {

        if (!sim_board->update_board(move))
            continue;

        int score = minimax(
            *sim_board, MAX_DEPTH - 1, false, alpha, beta
        );

        sim_board->undo_move(move);

        if (!best_move || score > best_score) {
            best_score = score;
            best_move = move;
        }

        alpha = std::max(alpha, best_score);
    }

    return best_move;
}

// ==================== ConnectConsoleUI ====================

ConnectConsoleUI::ConnectConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ConnectConsoleUI::setup_players() { // leh bgf::Player m4 player object 34an al function da bt3ml return ll array of 2 shared_ptr pointing to Player objects (human, random, or AI) w al player object da m4 hya al class ally hya bt3ml override ll choose_move() 34an kda 3mlna shared_ptr to bgf::Player<char> 34an y2dr y3ml polymorphism w y3ml override ll choose_move() ll subclasses (RandomPlayer, ConnectMinimaxPlayer)
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<ConnectMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> ConnectConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = 0;
    int y = 0;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter Where you want to place your Token: ";

    while (!(std::cin >> y) || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(5, y, player.get_symbol());
}