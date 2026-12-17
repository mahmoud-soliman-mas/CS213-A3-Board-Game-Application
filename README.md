# CS213-A3-Broad-Game-Application

## Team Members

| Name | | ID |

| Mahmoud Waleed Saad Ahmed | 20250807 |

| Ahmed Ismail Omran ALi | 20251006 |

| Ahmed Magdy Mahmoud | 20250047 |

| Abdulrahman Shawky Mahmoud | 20250363 |



A collection of console-based board games built in C++ for the **CS213** assignment. The project uses a shared template framework for boards, players, moves, console input/output, and game execution.

## Games

The main menu includes eight games:

| Menu option | Game |
|---|---|
| 1 | Numerical Tic-Tac-Toe |
| 2 | Memory Tic-Tac-Toe |
| 3 | SUS |
| 4 | 5 x 5 Tic-Tac-Toe |
| 5 | Misere Tic-Tac-Toe |
| 6 | Diamond Tic-Tac-Toe |
| 7 | 4 x 4 Tic-Tac-Toe |
| 8 | Pyramid Tic-Tac-Toe |

Two-player matches can use human players or the computer player implementations provided by the framework.

## Features

- Shared C++ board-game framework
- Human, random-computer, and smart-AI player types
- Turn-based game engine with win, lose, and draw detection
- Console menus and board displays
- Separate board-rule, player, and console-UI implementations
- Support for standard board placement and piece-moving moves

## Requirements

- A C++17-compatible compiler
- A terminal or console
- One of:
  - `g++` on Linux or macOS
  - MinGW or MSYS2 `g++` on Windows
  - Visual Studio Code with the C/C++ extension

## Running the Project

From the repository root, compile every implementation file with `g++`:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp *.cpp diamond/*.cpp -o board_games
```

Then run:

```bash
./board_games
```

On Windows with MinGW, run:

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp *.cpp diamond/*.cpp -o board_games.exe
.\board_games.exe
```

Select a game from the main menu and enter the requested player names and move coordinates.

## Player Types

When setting up a player, the console prompts for:

1. **Human** - the player enters moves through the terminal.
2. **Random Computer** - the player chooses a valid move randomly.
3. **Smart AI** - the player uses a game-specific strategy or search implementation.

## Project Structure

```text
.
|-- main.cpp                 # Main application menu
|-- BoardGame_Framework.h    # Board, Move, Player, UI, and GameEngine templates
|-- Game3.cpp/.h             # 5 x 5 Tic-Tac-Toe
|-- Game7.cpp/.h             # 4 x 4 Tic-Tac-Toe
|-- Meomory_XO.cpp/.h        # Memory Tic-Tac-Toe
|-- Misere.cpp/.h            # Misere Tic-Tac-Toe
|-- Numerical.cpp/.h         # Numerical Tic-Tac-Toe
|-- SUS.cpp/.h               # SUS
|-- Pyramid.cpp/.h           # Pyramid Tic-Tac-Toe
|-- XO_Game.cpp/.h           # General Tic-Tac-Toe implementation
|-- Obstacles.cpp/.h         # Obstacles board implementation
|-- diamond/                 # Diamond Tic-Tac-Toe implementation
`-- .vscode/tasks.json        # Visual Studio Code build task
```

## Framework Overview

`BoardGame_Framework.h` provides the reusable foundation:

- `bgf::Move<T>` describes a move and, for piece-moving games, its source position.
- `bgf::Board<T>` defines board state and abstract rule methods.
- `bgf::Player<T>` represents human or computer players.
- `bgf::UI<T>` separates console interaction from game rules.
- `bgf::ConsoleUI<T>` provides a terminal board renderer.
- `bgf::GameEngine<T>` manages turns and evaluates game status.

Each game extends `bgf::Board<T>` and usually provides its own console UI and AI or random player classes.
