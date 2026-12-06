#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <string>
#include <vector>


class NumericalConsoleUI : public bgf::ConsoleUI<int> {
private:
// Built the right kind of player (Human, Random, or AI)
    std::shared_ptr<bgf::Player<int>> Create_player(const std::string& name,  int symbol , bgf::PlayerType type);
    static std::vector<int> Available_numbers(const bgf::Player<int>& Player);  // ترجع  الارقام المتاحة للاعب

    int read_int(const std::string& prompt, int low, int high) const; // ترجع رقم صحيح من المستخدم بين الحدين low و high 

    public:

    NumericalConsoleUI();

    void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override; // 2D
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override; // 2 players fixeddddd
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override; //  ترجع حركة اللاعب البشري <><><><><><><> 
// i think done;;;;;;;
};
