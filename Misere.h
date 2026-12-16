#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>
#include <optional>
#include <string>
#include <array>



class MisereBoard : public bgf::BoardGame<char> {
public:

static constexpr char BLANK = ' ';
static constexpr int SIZE = 3; // Example size, adjust as needed

bool has_line(char symbol) const;

public :
MisereBoard();

bool update_board(const bgf::Move<char>& move) override;
bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

std::unique_ptr<bgf::Board<char>> clone() const override;
std::vector<bgf::Move<char>> get_valid_moves() const override;
void display() const override;
}
#endif /* MisereBoard_h */

//=====================================================================//


#ifndef "MisereConsoleUI_h"
#define "MisereConsoleUI_h"

#include "MisereBoard.h"

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI() = default;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_move(const bgf::Player<char>& player) override;
};

#endif


//============================================================================================//

class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    bgf::Player<char> self_player;
    bgf::Player<char> opponent_player;

    int minimax(const bgf::Board<char>& board, int depth, bool is_maximizing) const;

    public:
    MisereMinimaxPlayer(std::string name, char symbol)
    std::optional<bgf::Move<char>> choose_move() override;    
};

