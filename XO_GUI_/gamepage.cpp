#include "gamepage.h"

#include <QButtonGroup>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QStyle>
#include <QVBoxLayout>

namespace {

QLabel* makeLabel(const QString& text, const char* objectName)
{
    auto* label = new QLabel(text);
    label->setObjectName(objectName);
    return label;
}

void repolish(QWidget* w)
{
    w->style()->unpolish(w);
    w->style()->polish(w);
}

const QString kDot = QString(QChar(0x25CF));
const QString kBullet = QString(QChar(0x2022));
const QString kMiddleDot = QString(QChar(0x00B7));

} // namespace

GamePage::GamePage(const GameSpec& spec, QWidget* parent)
    : QWidget(parent), m_spec(spec)
{
    setObjectName("page");

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(40, 24, 40, 16);
    root->setSpacing(12);

    const QString number = QString("%1").arg(spec.number, 2, 10, QChar('0'));

    // header
    root->addWidget(makeLabel("GAME " + number + " / STRATEGY COLLECTION", "eyebrow"));
    root->addWidget(makeLabel(spec.title, "pageTitle"));
    auto* desc = makeLabel(spec.description, "muted");
    desc->setWordWrap(true);
    root->addWidget(desc);

    auto* chips = new QHBoxLayout;
    chips->setSpacing(8);
    for (const QString& badge : spec.badges)
        chips->addWidget(makeLabel(badge, "chip"));
    chips->addStretch();
    root->addLayout(chips);

    // body: board on the left, console on the right
    auto* body = new QHBoxLayout;
    body->setSpacing(18);
    body->addWidget(buildBoardCard(), 1);
    body->addWidget(buildSidePanel(), 0);
    root->addLayout(body, 1);

    // footer
    auto* footer = new QHBoxLayout;
    footer->addWidget(makeLabel("TITAN GRID " + kMiddleDot + " RULES " + kMiddleDot + " ACTION", "muted"));
    footer->addStretch();
    footer->addWidget(makeLabel("GAME " + number, "muted"));
    root->addLayout(footer);

    setScores(0, 0);
    setCurrentPlayer(0);
    setTurnNumber(1);
}

QFrame* GamePage::buildBoardCard()
{
    auto* card = new QFrame;
    card->setObjectName("card");
    auto* lay = new QVBoxLayout(card);
    lay->setContentsMargins(18, 14, 18, 14);
    lay->setSpacing(10);

    auto* head = new QHBoxLayout;
    head->addWidget(makeLabel("BOARD / LIVE MATCH", "eyebrow"));
    head->addStretch();
    head->addWidget(makeLabel(kDot + " LIVE", "live"));
    lay->addLayout(head);

    m_board = new BoardWidget;
    m_board->setLayoutSpec(m_spec.rows, m_spec.cols, m_spec.shape);
    connect(m_board, &BoardWidget::cellClicked, this, &GamePage::cellClicked);
    lay->addWidget(m_board, 1);

    m_hint = makeLabel(m_spec.hint, "muted");
    m_hint->setWordWrap(true);
    lay->addWidget(m_hint);

    // picker: column selector / letters / numbers
    if (!m_spec.choices.isEmpty()) {
        auto* row = new QHBoxLayout;
        row->setSpacing(6);
        row->addWidget(makeLabel(m_spec.choiceLabel, "eyebrow"));

        auto* group = new QButtonGroup(this);
        group->setExclusive(true);
        for (const QString& choice : m_spec.choices) {
            auto* b = new QPushButton(choice);
            b->setProperty("role", "choice");
            b->setCheckable(true);
            b->setCursor(Qt::PointingHandCursor);
            group->addButton(b);
            row->addWidget(b);
            connect(b, &QPushButton::clicked, this, [this, choice] {
                m_choice = choice;
                emit choiceSelected(choice);
            });
            if (m_choice.isEmpty()) {
                m_choice = choice;
                b->setChecked(true);
            }
        }
        row->addStretch();
        lay->addLayout(row);
    }
    return card;
}

QFrame* GamePage::makePlayerRow(int index)
{
    auto* row = new QFrame;
    row->setObjectName("playerRow");
    row->setFixedHeight(46);
    auto* h = new QHBoxLayout(row);
    h->setContentsMargins(10, 6, 14, 6);

    auto* badge = makeLabel(index == 0 ? m_spec.symbol1 : m_spec.symbol2, "playerBadge");
    badge->setProperty("side", QString(index == 0 ? "x" : "o"));
    badge->setFixedSize(26, 26);
    badge->setAlignment(Qt::AlignCenter);

    auto* name = makeLabel((index == 0 ? m_spec.player1 : m_spec.player2).toUpper(), "playerName");
    m_scoreLabels[index] = makeLabel("0", "score");

    h->addWidget(badge);
    h->addWidget(name);
    h->addStretch();
    h->addWidget(m_scoreLabels[index]);
    return row;
}

QFrame* GamePage::buildSidePanel()
{
    auto* card = new QFrame;
    card->setObjectName("card");
    card->setFixedWidth(300);
    auto* lay = new QVBoxLayout(card);
    lay->setContentsMargins(18, 16, 18, 16);
    lay->setSpacing(10);

    lay->addWidget(makeLabel("MATCH CONSOLE", "eyebrow"));
    lay->addWidget(makeLabel("Player standings", "sectionTitle"));
    lay->addWidget(makePlayerRow(0));
    lay->addWidget(makePlayerRow(1));

    auto* move = new QFrame;
    move->setObjectName("currentMove");
    auto* ml = new QVBoxLayout(move);
    ml->setContentsMargins(12, 8, 12, 8);
    ml->setSpacing(2);
    ml->addWidget(makeLabel("CURRENT MOVE", "eyebrow"));
    auto* mrow = new QHBoxLayout;
    m_currentName = makeLabel("", "currentName");
    m_turnLabel = makeLabel("", "muted");
    mrow->addWidget(m_currentName);
    mrow->addStretch();
    mrow->addWidget(m_turnLabel);
    ml->addLayout(mrow);
    lay->addWidget(move);

    lay->addSpacing(4);
    lay->addWidget(makeLabel("RULES BRIEFING", "eyebrow"));
    for (const QString& rule : m_spec.rules) {
        auto* r = makeLabel(kBullet + "  " + rule, "ruleText");
        r->setWordWrap(true);
        lay->addWidget(r);
    }

    lay->addStretch();
    lay->addWidget(makeLabel("MATCH CONTROLS", "eyebrow"));

    auto* undo = new QPushButton("Undo move");
    undo->setProperty("role", "ghost");
    undo->setCursor(Qt::PointingHandCursor);
    connect(undo, &QPushButton::clicked, this, &GamePage::undoRequested);
    lay->addWidget(undo);

    m_pauseBtn = new QPushButton("Pause match");
    m_pauseBtn->setProperty("role", "gold");
    m_pauseBtn->setCursor(Qt::PointingHandCursor);
    connect(m_pauseBtn, &QPushButton::clicked, this, [this] {
        setPaused(!m_paused);
        emit pauseToggled(m_paused);
    });
    lay->addWidget(m_pauseBtn);

    return card;
}

void GamePage::setScores(int player1, int player2)
{
    m_scoreLabels[0]->setText(QString::number(player1));
    m_scoreLabels[1]->setText(QString::number(player2));
}

void GamePage::setCurrentPlayer(int index)
{
    const int i = (index == 0) ? 0 : 1;
    m_currentName->setText((i == 0 ? m_spec.player1 : m_spec.player2).toUpper());
    m_currentName->setProperty("side", QString(i == 0 ? "x" : "o"));
    repolish(m_currentName);
}

void GamePage::setTurnNumber(int turn)
{
    m_turnLabel->setText(QString("TURN %1").arg(turn, 2, 10, QChar('0')));
}

void GamePage::setStatusText(const QString& text)
{
    m_hint->setText(text);
}

void GamePage::setPaused(bool paused)
{
    m_paused = paused;
    m_board->setInteractive(!paused);
    m_pauseBtn->setText(paused ? "Resume match" : "Pause match");
}
