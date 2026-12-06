#include <iostream>
#include <memory>

#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalConsoleUI.h"

int main() {
    auto ui    = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();

    // الـ UI يسأل عن الأسامي و الأنواع و يرجّع اللاعبين
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();   // اللعبة تشتغل لحد فوز أو تعادل

    return 0;
}