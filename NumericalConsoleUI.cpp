#include "NumericalConsoleUI.h"
#include "NumericalBoard.h"
#include "NumericalMinimaxPlayer.h"

#include <algorithm>
#include <cstdlib>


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


    return {create_player(name1, 1, type1), create_player(name2, 2, type2)};
}




// Human movie input
std::vector<int> NumericalConsoleUI::Available_numbers(const bgf::Player<int>& player) {
    std::array<bool, 10>  used{};
    if (const bgf::Board<int>* board = player.get_board_ptr()) {
        for (const auto& row : board->get_matrix()) {
            for (int v : row) {
                if (v != 0) used[v] = true;
            }
        }
    }


    std::vector<int> result;
    for(int n = 1;n <=9 ;n++) {
        if (n % 2 == player.get_symbol() % 2 && !used[n]) {
            result.push_back(n);
        return result;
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
    if (Available.empty()) retutn std::nullopt;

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