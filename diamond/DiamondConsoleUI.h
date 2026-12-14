#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    // Ask for names and types (Human / Random / Smart AI)
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    // Ask a human player only
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};