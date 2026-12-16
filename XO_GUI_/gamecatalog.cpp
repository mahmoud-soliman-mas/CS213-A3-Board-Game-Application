#include "gamecatalog.h"

namespace {

const QString kTimes = QString(QChar(0x00D7));   // the multiplication sign

QString dim(int a, int b, const QString& tail)
{
    return QString::number(a) + kTimes + QString::number(b) + " " + tail;
}

QStringList range(int from, int to)
{
    QStringList out;
    for (int i = from; i <= to; ++i) out << QString::number(i);
    return out;
}

QStringList letters()
{
    QStringList out;
    for (char c = 'A'; c <= 'Z'; ++c) out << QString(QChar(c));
    return out;
}

const QString kTwoPlayers = "2 PLAYER MODE";

} // namespace

const QVector<GameSpec>& gameCatalog()
{
    static const QVector<GameSpec> catalog = {
        { 1, "SUS",
          "Form S-U-S sequences and score points.",
          "Place letters to build S-U-S sequences. Every sequence adds a point.",
          { dim(3, 3, "PATTERN"), kTwoPlayers },
          3, 3, BoardShape::Rectangle,
          "S Player", "U Player", "S", "U", "", {},
          { "Place your letter in any empty square.",
            "Every S-U-S sequence scores one point.",
            "Most sequences when the board is full wins." },
          "Click an empty square to place your letter." },

        { 2, "Four-in-a-row",
          "Connect four marks in a line.",
          "Drop marks into columns and connect four in a row.",
          { dim(6, 7, "CONNECT"), kTwoPlayers },
          6, 7, BoardShape::Rectangle,
          "Player X", "Player O", "X", "O", "COLUMN SELECTOR", range(1, 7),
          { "Pick a column to place a mark.",
            "Marks settle in the lowest free square.",
            "Connect four in any direction to win." },
          "Choose a column to drop your mark." },

        { 3, "5" + kTimes + "5 Tic Tac Toe",
          "Collect the most three-in-a-row lines.",
          "Fill the 5x5 grid and collect the most three-in-a-row lines.",
          { dim(5, 5, "SCORE RACE"), kTwoPlayers },
          5, 5, BoardShape::Rectangle,
          "Player X", "Player O", "X", "O", "", {},
          { "Place marks until one square remains.",
            "24 moves in total, 12 for each player.",
            "Most three-in-a-row sequences wins." },
          "Click an empty square. 24 moves in total." },

        { 4, "Word Tic-tac-toe",
          "Build a valid three-letter word.",
          "Place letters and build valid three-letter words in a straight line.",
          { dim(3, 3, "WORD PLAY"), kTwoPlayers },
          3, 3, BoardShape::Rectangle,
          "Player X", "Player O", "X", "O", "LETTER", letters(),
          { "Place one letter per turn.",
            "Build on letters already on the board.",
            "First valid three-letter word wins." },
          "Pick a letter, then click an empty square." },

        { 5, QString::fromUtf8("Mis\xC3\xA8re Tic Tac Toe"),
          "The reverse challenge: avoid three in a line.",
          "The reverse challenge: avoid making a line of three.",
          { dim(3, 3, "REVERSE"), kTwoPlayers },
          3, 3, BoardShape::Rectangle,
          "Player X", "Player O", "X", "O", "", {},
          { "Avoid completing three marks in a line.",
            "Completing a line of three loses.",
            "A full board with no line is a draw." },
          "Caution: completing a line of three loses the match." },

        { 6, "Diamond Tic-Tac-Toe",
          "Complete a line of three and a line of four.",
          "Complete a line of three and a line of four in different directions.",
          { dim(5, 5, "DUAL LINE"), kTwoPlayers },
          5, 5, BoardShape::Diamond,
          "Player X", "Player O", "X", "O", "", {},
          { "Place X or O in any empty cell.",
            "Make a line of 3 and a line of 4 together.",
            "The two lines must run in different directions." },
          "Both lines must be completed by the same move." },

        { 7, "4" + kTimes + "4 Tic-Tac-Toe",
          "Slide your tokens to align three.",
          "Move one of your tokens to an adjacent empty square.",
          { dim(4, 4, "TACTICAL"), kTwoPlayers },
          4, 4, BoardShape::Rectangle,
          "Player X", "Player O", "X", "O", "", {},
          { "Move one token one step per turn.",
            "Horizontal or vertical steps only.",
            "Align three tokens to win." },
          "Select one of your tokens, then an adjacent empty square." },

        { 8, "Pyramid Tic-Tac-Toe",
          "Align three marks on a pyramid board.",
          "Align three marks on the pyramid-shaped board.",
          { "3 ROW PYRAMID", kTwoPlayers },
          3, 5, BoardShape::Pyramid,
          "Player X", "Player O", "X", "O", "", {},
          { "Place marks on the pyramid board.",
            "Rows hold 1, 3 and 5 squares.",
            "First to align three marks wins." },
          "Click an empty square on the pyramid." },

        { 9, "Numerical Tic-Tac-Toe",
          "Make a line that sums to 15.",
          "Combine numbers to make a line that adds up to 15.",
          { dim(3, 3, "MATH PLAY"), kTwoPlayers },
          3, 3, BoardShape::Rectangle,
          "Odd Player", "Even Player", "O", "E", "NUMBER", range(1, 9),
          { "Player 1 uses the odd numbers 1-9.",
            "Player 2 uses the even numbers 2-8.",
            "A line that sums to 15 wins." },
          "Pick a number, then click an empty square." },

        { 10, "Obstacles Tic-Tac-Toe",
          "Align four while blockers appear.",
          "Two new blockers appear after every round on a 6x6 board.",
          { dim(6, 6, "DYNAMIC"), kTwoPlayers },
          6, 6, BoardShape::Rectangle,
          "Player X", "Player O", "X", "O", "", {},
          { "Two obstacles are added each round.",
            "Blocked squares cannot be used.",
            "First to align four marks wins." },
          "Blocked squares are marked #." },

        { 13, "Memory Tic-Tac-Toe",
          "Marks hide as soon as they are placed.",
          "Marks disappear after placement. Remember the hidden positions.",
          { dim(3, 3, "MEMORY"), kTwoPlayers },
          3, 3, BoardShape::Rectangle,
          "Player X", "Player O", "X", "O", "", {},
          { "Marks are hidden right after placing.",
            "Remember where everyone played.",
            "First to align three hidden marks wins." },
          "Marks are hidden. Trust your memory." }
    };
    return catalog;
}
