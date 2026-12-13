#ifndef MisereBoard_h
#define MisereBoard_h

#include "BoardGame_Framework.h"
#include <memory>
#include <vector>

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