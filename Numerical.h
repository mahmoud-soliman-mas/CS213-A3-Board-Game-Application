#pragma once
 
#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <vector>
#include <string>

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;
    std::array<bool,10> used_numbers{}; 
    
public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};


//==========================================================================================//
// console.h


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

//====================================================================================================================//
// minimax.h

class NumericalMinimaxPlayer : public bgf::Player<int> {
    private:
        bgf::Player<int> opponent; // stand-in object that represents the other player
        static constexpr int WIN_SCORE = 100; // Score for a winning move

        int minimax(bgf::Board<int>& board, int depth, int ply, bool maximizing , int alpha , int beta) ; // Minimax algorithm implementation

        std::vector<bgf::Move<int>> ordered_moves(bgf::Board<int>& board, int side) const; // الحركو الافضل اللي هتتحرك الاول
        
        public:
        NumericalMinimaxPlayer(std::string name, int symbol);


        std::optional<bgf::Move<int>> choose_move() override; // Choose the best move (using minimax algorithm = 100)  تقريبا
};
