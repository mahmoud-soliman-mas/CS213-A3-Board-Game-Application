#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <array>
#include <optional>
#include <string>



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



//===================================================//
class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    // Ask for names and types (Human / Random / Smart AI)
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    // Ask a human player only
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

//===========================================================================//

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
