#ifndef MISERE_BOARD_H
#define MISERE_BOARD_H

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

class MisereBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = ' ';
    static constexpr int SIZE = 3;

    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

private:
    bool has_line(char symbol) const;
};

#endif