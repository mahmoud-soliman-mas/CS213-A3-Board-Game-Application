#pragma once
#include <QString>

// Titan Grid look: navy background, gold accents, X = blue, O = red.
// Widgets pick their style from objectName (#card, #eyebrow ...) or from
// the dynamic property "role" (nav / gold / ghost / choice).
namespace theme {

inline QString styleSheet()
{
    return QString::fromUtf8(R"QSS(
QMainWindow, QWidget#centralwidget, QWidget#page, QScrollArea { background: #0B1020; }
QScrollArea { border: none; }
QScrollArea > QWidget > QWidget { background: #0B1020; }

QLabel { background: transparent; color: #E8ECF5; font-size: 13px; }
QLabel#eyebrow { color: #C9A24B; font-size: 10px; font-weight: 700; }
QLabel#pageTitle { font-size: 26px; font-weight: 700; }
QLabel#heroTitle { font-size: 34px; font-weight: 700; }
QLabel#sectionTitle { font-size: 15px; font-weight: 700; }
QLabel#muted { color: #8A93AB; }
QLabel#ruleText { color: #8A93AB; font-size: 12px; }
QLabel#live { color: #3DDC97; font-size: 10px; font-weight: 700; }
QLabel#score { font-size: 20px; font-weight: 700; }
QLabel#playerName { font-size: 12px; font-weight: 700; }
QLabel#brandLabel { color: #E8ECF5; font-weight: 700; font-size: 13px; }
QLabel#chip { background: #1A2440; border: 1px solid #2C3A5E; border-radius: 9px;
              padding: 2px 10px; color: #B9C3DD; font-size: 10px; font-weight: 600; }
QLabel#playerBadge { border-radius: 13px; font-weight: 700; }
QLabel#playerBadge[side="x"] { background: #16294D; border: 1px solid #2F5FA8; color: #4C9AFF; }
QLabel#playerBadge[side="o"] { background: #3A1626; border: 1px solid #A8334F; color: #FF5C7A; }
QLabel#currentName { font-size: 15px; font-weight: 700; }
QLabel#currentName[side="x"] { color: #4C9AFF; }
QLabel#currentName[side="o"] { color: #FF5C7A; }

QFrame#navBar { background: #0A0F1C; border: none; border-bottom: 1px solid #1E2740; }
QFrame#card { background: #111A2E; border: 1px solid #232F4B; border-radius: 14px; }
QFrame#featured { background: #121C33; border: 1px solid #4A3F22; border-radius: 16px; }
QFrame#gameCard { background: #101830; border: 1px solid #232F4B; border-radius: 12px; }
QFrame#gameCard:hover { background: #15203D; border: 1px solid #C9A24B; }
QFrame#playerRow { background: #0E1628; border: 1px solid #232F4B; border-radius: 10px; }
QFrame#currentMove { background: #0E1628; border: 1px solid #6B5A2E; border-radius: 10px; }

QPushButton[role="nav"] { background: transparent; border: none; border-bottom: 2px solid transparent;
                          color: #8A93AB; padding: 8px 14px; font-size: 11px; font-weight: 700; }
QPushButton[role="nav"]:hover { color: #E8ECF5; }
QPushButton[role="nav"][active="true"] { color: #D4B063; border-bottom: 2px solid #C9A24B; }

QPushButton[role="gold"] { background: #C9A24B; color: #1A1405; border: none; border-radius: 10px;
                           padding: 10px 18px; font-weight: 700; }
QPushButton[role="gold"]:hover { background: #D9B45E; }
QPushButton[role="ghost"] { background: #141E36; color: #E8ECF5; border: 1px solid #2C3A5E;
                            border-radius: 10px; padding: 10px 18px; font-weight: 600; }
QPushButton[role="ghost"]:hover { border: 1px solid #C9A24B; }
QPushButton[role="choice"] { background: #141E36; color: #B9C3DD; border: 1px solid #2C3A5E;
                             border-radius: 11px; min-width: 22px; min-height: 22px;
                             padding: 0 6px; font-size: 11px; font-weight: 700; }
QPushButton[role="choice"]:checked { background: #C9A24B; color: #1A1405; border: 1px solid #C9A24B; }

QScrollBar:vertical { background: transparent; width: 10px; margin: 0; }
QScrollBar::handle:vertical { background: #2C3A5E; border-radius: 5px; min-height: 30px; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }

QListWidget { background: #111A2E; border: 1px solid #232F4B; border-radius: 10px;
              padding: 6px; color: #E8ECF5; }
QListWidget::item { padding: 8px; border-bottom: 1px solid #1E2740; }
)QSS");
}

} // namespace theme
