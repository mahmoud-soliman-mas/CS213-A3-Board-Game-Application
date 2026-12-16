#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>



class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';    // playable empty cell من frame عادي
    static constexpr char OUTSIDE = '#';  // cell outside the diamond (never playable)   عشان ال center
    static constexpr int SIZE = 7;    // 7 x 7
    static constexpr int CENTER = 3; // ال center 
    static constexpr int TOTAL_CELLS = 25;

    int longest_run(char symbol, int dx, int dy) const;

    bool has_winning_shape(char symbol) const;

public:
    DiamondBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    std::vector<std::vector<char>> get_display_matrix() const override;
};
