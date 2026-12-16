#include "DiamondConsoleUI.h"
#include "DiamondMinimaxPlayer.h"
#include <iostream>
#include <limits>
#include <string>


DiamondConsoleUI::DiamondConsoleUI() 
: bgf::ConsoleUI<char>(2) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<DiamondMinimaxPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };
        return {
            create_player("Player X", 'X'),
            create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x , y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0 to 6, inside the diamond): ";


    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6 ) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x , y , player.get_symbol());
}