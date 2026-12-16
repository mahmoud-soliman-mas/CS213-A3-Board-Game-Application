#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <random>
#include <utility>
#include <vector>
#include <optional>
#include <string>

class ObstaclesBoard : public bgf::Board<char> {
public:
    static constexpr char BLANK = ' ';
    static constexpr char OBSTACLE = '#';
    static constexpr int  SIZE = 6;
    static constexpr int  WIN_LENGTH = 4;
    static constexpr int  OBSTACLES_PER_ROUND = 2;

    ObstaclesBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int count_empty_cells() const;
    int count_obstacles() const;

private:
    using Cell = std::pair<int, int>;

    bool has_line(char symbol) const;
    std::vector<Cell> add_random_obstacles(int count);

    std::mt19937 rng{ std::random_device{}() };
    std::vector<std::vector<Cell>> obstacle_history;
    bool spawn_enabled = true;
};

//=====================================================================================================================//

//ConsoleUI
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class ObstaclesConsoleUI : public bgf::ConsoleUI<char> {
public:
    ObstaclesConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

// ======================================================================================================================//

//Minimax

class ObstaclesMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;
    static constexpr int WIN_SCORE = 1000;

    bgf::Player<char> me;
    bgf::Player<char> opponent;

    int evaluate(const bgf::Board<char>& sim_board) const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_my_turn) const;

public:
    ObstaclesMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
