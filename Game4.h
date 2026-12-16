#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

class Game4_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int total_moves = 9;
    static std::unordered_set<std::string> words;
    static void load_dictionary();
    static bool is_word(char a, char b, char c);
    bool board_has_word() const;

public:
    Game4_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool dictionary_loaded() const;
};

class Game4_MinimaxPlayer : public bgf::Player<char> {
private:
    int max_depth;

    int minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    Game4_MinimaxPlayer(std::string name, char symbol, int depth = 3);
    std::optional<bgf::Move<char>> choose_move() override;
};

class Game4_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Game4_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};