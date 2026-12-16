
#ifndef CS213_A3_BROAD_GAME_APPLICATION_PYRAMID_H
#define CS213_A3_BROAD_GAME_APPLICATION_PYRAMID_H
#include "BoardGame_Framework.h"

class Pyramid_Board : public bgf::Board<char> {
protected:
    static constexpr char BLANK = ' ';
    static constexpr char INVALID = '#';
    static constexpr int TOTAL_CELLS = 9;   // 1 + 3 + 5 playable squares

    bool is_playable(int x, int y) const;

public:
    Pyramid_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};


// =============== MinMaxPlayer ===================
class Pyramid_MinMaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;

    int minimax(
        bgf::Board<char>& sim_board,
        int depth,
        bool is_maximizing,
        int alpha,
        int beta
    ) const;

public:
    Pyramid_MinMaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};


// ============= Console UI =================
class Pyramid_ConsolUI : public bgf::ConsoleUI<char> {
public:
    Pyramid_ConsolUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif //CS213_A3_BROAD_GAME_APPLICATION_PYRAMID_H