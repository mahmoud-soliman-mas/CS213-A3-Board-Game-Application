#pragma once

#include "BoardGame_Framework.h"
#include <optional>
#include <string>


class DiamondMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;    // how many moves ahead the AI thinks
    static constexpr int WIN_SCORE = 1000;

    // Two "dummy" players, only used to ask the board
    bgf::Player<char> me;
    bgf::Player<char> opponent;

    int evaluate(const bgf::Board<char>& sim_board) const;

    int minimax(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const;

public:
    DiamondMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};