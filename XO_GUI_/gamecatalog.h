#pragma once
#include <QString>
#include <QStringList>
#include <QVector>

enum class BoardShape { Rectangle, Pyramid, Diamond };

// Everything the GUI needs to know about one game (no game logic here).
struct GameSpec {
    int number;              // number used in the assignment (1..10, 13)
    QString title;
    QString blurb;           // short text on the home-screen card
    QString description;     // one line under the title on the game page
    QStringList badges;      // small chips under the description
    int rows;
    int cols;
    BoardShape shape;
    QString player1;         // names shown in "Player standings"
    QString player2;
    QString symbol1;         // text inside the round badge
    QString symbol2;
    QString choiceLabel;     // e.g. "COLUMN SELECTOR" (empty = no picker)
    QStringList choices;     // picker buttons (columns, letters, numbers)
    QStringList rules;       // "Rules briefing" bullets
    QString hint;            // text under the board
};

// The 11 games of the prototype, in prototype order.
const QVector<GameSpec>& gameCatalog();
