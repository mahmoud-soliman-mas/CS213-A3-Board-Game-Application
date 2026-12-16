#pragma once
 
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class Game3_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int total_moves = 24;
public:
    Game3_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    static int count_sequences(const std::vector<std::vector<char>>& grid, char symbol);
};

class Game3_MinimaxPlayer : public bgf::Player<char> {
private:
    int max_depth;

    char opponent_symbol() const; 
    int evaluate(const bgf::Board<char>& b) const;
    int minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    Game3_MinimaxPlayer(std::string name, char symbol, int depth = 4);
    std::optional<bgf::Move<char>> choose_move() override;
};

class Game3_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Game3_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};