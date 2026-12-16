#include <iostream>
#include <memory>

#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalConsoleUI.h"
#include "Meomory_XO.h"
#include "SUS.h"

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();  // crea ال console ui object
    auto board = std::make_shared<NumericalBoard>();   // fresh board object
    auto players = ui->setup_players(); // setup players (human, random, or AI)

    bgf::GameEngine<int> engine(board, players, ui); // عملت هنا int عشان دي numerical ارقاااااااام
    engine.run();
}

void play_memory_xo() {
    auto ui = std::make_shared<MemoryXO_ConsolUI>(); // نفس الكلام ف كل حاجة بقى بعد كدة بس على memory xo
    auto board = std::make_shared<MemoryXO_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    ui->display_board_matrix(board->get_board_matrix());
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>(); // نفس الكلام ف كل حاجة بقى بعد كدة بس على memory xo
    auto board = std::make_shared<SUS_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    std::cout << "Final Score: "<< players[0]->get_name() << " = " << board->get_score_S() << ", " << players[1]->get_name() << " = " << board->get_score_U() << std::endl;
}

int main() {   // menuuu
    int choice = -1;      // int choice عملي undefined behavior !!!!!.

    while (choice != 0) {
        std::cout << "\n===== GAMES MENU =====\n";
        std::cout << "1. Numerical Tic-Tac-Toe\n";
        std::cout << "2. Memory Tic-Tac-Toe\n";
        std::cout << "3. SUS\n";
        std::cout << "0. Exit\n";
        std::cout << "> ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;    // هنا بسأل البرنامج هل سبب الفشل ف الادخال ف منطقي اما اه او لا عشان ميتوهش 
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = -1;
        }

        if (choice == 1) {    // ال menu المنطقي بتاعنا
            play_numerical();
        } else if (choice == 2) {
            play_memory_xo();
        } else if (choice == 3) {
            play_sus();
        } else if (choice != 0) {
            std::cout << "Invalid choice.\n";
        }
        
    }

    std::cout << "Goodbye!\n";
    return 0;
}
