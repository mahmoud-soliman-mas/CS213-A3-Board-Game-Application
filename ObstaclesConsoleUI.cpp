#include "ObstaclesConsoleUI.h"
#include "ObstaclesBoard.h"
#include "ObstaclesMinimaxPlayer.h"
#include <iostream>
#include <limits>

ObstaclesConsoleUI::ObstaclesConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<ObstaclesMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
    const int max_index = ObstaclesBoard::SIZE - 1;
    int x, y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to " << max_index << "): ";

    while (!(std::cin >> x >> y) || x < 0 || x > max_index || y < 0 || y > max_index) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and "
            << max_index << ": ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
