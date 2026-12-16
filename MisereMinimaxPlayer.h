#include "BoardGame_Framework.h"
#include <optional>
#include <string>


class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    bgf::Player<char> self_probe;
    bgf::Player<char> opponent_probe;

    int minimax(bgf::Board<char>& board, int depth, bool is_maximizing) const;

public:
    MisereMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

