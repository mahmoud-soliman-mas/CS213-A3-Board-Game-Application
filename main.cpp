#include <iostream>
#include <memory>

#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalConsoleUI.h"
#include "Meomory_XO.h"
#include "MisereBoard.h"        // new
#include "MisereConsoleUI.h"    // new
#include "Game7.h"
#include "diamond/DiamondBoard.h"
#include "diamond/DiamondConsoleUI.h"
#include "Pyramid.h"

#include "Game3.h"

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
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

void play_4x4_XO() {
    auto ui = std::make_shared<Game7_ConsolUI>();

    auto board = std::make_shared<Game7_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    ui->display_board_matrix(board->get_board_matrix());
}

// new: same pattern as the other two games
void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);   // char because the cells are X / O
    engine.run();
}
Void play_game3() {
    auto ui = std::make_shared<Game3_ConsoleUI>();
    auto board = std::make_shared<Game3_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

int main() {
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n===== GAMES MENU =====\n";
        std::cout << "1. Numerical Tic-Tac-Toe\n";
        std::cout << "2. Memory Tic-Tac-Toe\n";
        std::cout << "3. 5x5 Tic-Tac-Toe\n";
        std::cout << "5. Misere Tic-Tac-Toe\n";
        std::cout << "7. 4x4 Tic-Tac-Toe\n";
        std::cout << "0. Exit\n";
        std::cout << "> ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = -1;
        }

        if (choice == 1) {
            play_numerical();
        } else if (choice == 2) {
            play_memory_xo();
        } else if (choice == 3) {
            play_game3();
        } else if (choice == 5) {          // new
            play_misere();
        }
        else if (choice == 7) {
            play_4x4_XO();
        }
        else if (choice != 0) {
            std::cout << "Invalid choice.\n";
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
#include <iostream>
#include <memory>
#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalConsoleUI.h"
#include "Meomory_XO.h"
#include "MisereBoard.h"        // new
#include "MisereConsoleUI.h"    // new
#include "Game7.h"
#include "SUS.h"

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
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

void play_4x4_XO() {
    auto ui = std::make_shared<Game7_ConsolUI>();

    auto board = std::make_shared<Game7_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    ui->display_board_matrix(board->get_board_matrix());
}

// new: same pattern as the other two games
void play_misere() {
    auto ui = std::make_shared<MisereConsoleUI>();
    auto board = std::make_shared<MisereBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}


void play_diamond() {
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto board = std::make_shared<DiamondBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
}

void play_Pyramid() {
    auto ui = std::make_shared<Pyramid_ConsolUI>();
    auto board = std::make_shared<Pyramid_Board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();
    ui->display_board_matrix(board->get_board_matrix());
}

int main() {
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n===== GAMES MENU =====\n";
        std::cout << "1. Numerical Tic-Tac-Toe\n";
        std::cout << "2. Memory Tic-Tac-Toe\n";
        std::cout << "5. Misere Tic-Tac-Toe\n";
        std::cout << "6. Diamonde Tic-Tac-Toe\n";
        std::cout << "7. 4x4 Tic-Tac-Toe\n";
        std::cout << "8. Pyramid Tic-Tac-Toe\n";
        std::cout << "3. SUS\n";
        std::cout << "0. Exit\n";
        std::cout << "> ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            choice = -1;
        }

        if (choice == 1) {
            play_numerical();
        } else if (choice == 2) {
            play_memory_xo();
        } else if (choice == 3) {
            play_sus();
        } else if (choice == 5) {          // new
            play_misere();
        }
        else if (choice == 6) {
        play_diamond();
        }
        else if (choice == 7) {
            play_4x4_XO();
        }

        else if (choice == 8) {
            play_Pyramid();
        }
        else if (choice != 0) {
            std::cout << "Invalid choice.\n";
        }
        
    }

    std::cout << "Goodbye!\n";
    return 0;
}