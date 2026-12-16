#ifndef "MisereConsoleUI_h"
#define "MisereConsoleUI_h"

#include "BoardGame_Framework.h"
#include "MisereBoard.h"
#include <memory>
#include <array>
#include <optional>

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI() = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_move(const bgf::Player<char>& player) override;
};

#endif