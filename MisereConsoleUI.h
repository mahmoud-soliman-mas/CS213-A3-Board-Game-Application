#ifndef MISERE_CONSOLE_UI_H
#define MISERE_CONSOLE_UI_H

#include "BoardGame_Framework.h"
#include "MisereBoard.h"
#include <memory>
#include <array>
#include <optional>

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif