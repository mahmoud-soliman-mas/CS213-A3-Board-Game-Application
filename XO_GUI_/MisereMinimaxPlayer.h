#ifndef MisereMinimaxPlayer_h
#define MisereMinimaxPlayer_h

#include "BoardGame_Framework.h"
#include <optional>
#include <string>

class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    // Probes are used to ask the board "did this side complete a line?"
    bgf::Player<char> self_probe;
    bgf::Player<char> opponent_probe;

    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    MisereMinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

#endif