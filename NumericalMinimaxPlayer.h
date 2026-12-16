#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <array>


class NumericalMinimaxPlayer : public bgf::Player<int> {
    private:
        bgf::Player<int> opponent; // stand-in object that represents the other player
        static constexpr int WIN_SCORE = 100; // Score for a winning move

        int minimax(bgf::Board<int>& board, int depth, int ply, bool maximizing , int alpha , int beta) ; // Minimax algorithm implementation

        std::vector<bgf::Move<int>> ordered_moves(bgf::Board<int>& board, int side) const; // الحركو الافضل اللي هتتحرك الاول
        
        public:
        NumericalMinimaxPlayer(std::string name, int symbol);


        std::optional<bgf::Move<int>> choose_move() override; // Choose the best move (using minimax algorithm = 100)  تقريبا
};