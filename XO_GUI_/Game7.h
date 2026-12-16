#ifndef CS213_A3_BROAD_GAME_APPLICATION_GAME7_H
#define CS213_A3_BROAD_GAME_APPLICATION_GAME7_H

#include "BoardGame_Framework.h"
#include <memory>
#include <string>


// ============ Board ================
class Game7_Board: public bgf::Board<char> {
public:
    static constexpr char BLANK = ' ';   // public: the GUI reads empty cells with it
    Game7_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char> &player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    virtual std::vector<std::vector<char>> get_display_matrix() const override;
};


// =============== MinMaxPlyer ===================
class Game7_MinMaxPlayer:public bgf::Player<char> {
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

    Game7_MinMaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
    int evaluate_board(const bgf::Board<char>& sim_board) const;
};


#ifndef GAME7_GUI   // console classes are not needed by the Qt build
// ============= Console UI =================
class Game7_ConsolUI : public bgf::ConsoleUI<char> {
public:
    Game7_ConsolUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
#endif // GAME7_GUI


// ============= Player factory (used by the GUI, no console prompts) =============
// type: HUMAN  -> plain Player (the GUI collects the clicks)
//       RANDOM -> bgf::RandomPlayer
//       AI     -> Game7_MinMaxPlayer
std::shared_ptr<bgf::Player<char>> make_game7_player(
    bgf::PlayerType type, const std::string& name, char symbol);


#endif //CS213_A3_BROAD_GAME_APPLICATION_GAME7_H