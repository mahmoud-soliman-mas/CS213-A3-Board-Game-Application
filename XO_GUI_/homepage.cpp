#include "homepage.h"
#include "boardwidget.h"

#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMouseEvent>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

namespace {

QLabel* makeLabel(const QString& text, const char* objectName)
{
    auto* label = new QLabel(text);
    label->setObjectName(objectName);
    return label;
}

const QString kArrowUp = QString(QChar(0x2197));
const QString kArrowRight = QString(QChar(0x2192));
const QString kMiddleDot = QString(QChar(0x00B7));
const QString kTimes = QString(QChar(0x00D7));

} // namespace

// ---------------------------------------------------------------- GameCard

GameCard::GameCard(int index, const GameSpec& spec, QWidget* parent)
    : QFrame(parent), m_index(index)
{
    setObjectName("gameCard");
    setCursor(Qt::PointingHandCursor);
    setMinimumHeight(96);

    auto* lay = new QVBoxLayout(this);
    lay->setContentsMargins(16, 14, 16, 14);
    lay->setSpacing(4);

    auto* top = new QHBoxLayout;
    top->addWidget(makeLabel(QString("%1").arg(spec.number, 2, 10, QChar('0')), "eyebrow"));
    top->addStretch();
    top->addWidget(makeLabel(kArrowUp, "muted"));
    lay->addLayout(top);

    lay->addWidget(makeLabel(spec.title, "sectionTitle"));
    auto* blurb = makeLabel(spec.blurb, "muted");
    blurb->setWordWrap(true);
    lay->addWidget(blurb);
    lay->addStretch();

    // let clicks on the labels reach the card
    const auto labels = findChildren<QLabel*>();
    for (QLabel* l : labels) l->setAttribute(Qt::WA_TransparentForMouseEvents);
}

void GameCard::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) emit clicked(m_index);
}

// ---------------------------------------------------------------- HomePage

HomePage::HomePage(QWidget* parent) : QWidget(parent)
{
    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);

    auto* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);

    auto* content = new QWidget;
    content->setObjectName("page");
    scroll->setWidget(content);

    auto* lay = new QVBoxLayout(content);
    lay->setContentsMargins(40, 28, 40, 28);
    lay->setSpacing(16);

    const auto& catalog = gameCatalog();

    lay->addWidget(makeLabel("THE STRATEGY COLLECTION", "eyebrow"));

    // featured game (Four-in-a-row, as in the prototype)
    int featuredIndex = 0;
    for (int i = 0; i < catalog.size(); ++i)
        if (catalog[i].number == 2) featuredIndex = i;
    const GameSpec& fs = catalog[featuredIndex];

    auto* featured = new QFrame;
    featured->setObjectName("featured");
    auto* fl = new QHBoxLayout(featured);
    fl->setContentsMargins(28, 24, 28, 24);
    fl->setSpacing(24);

    auto* left = new QVBoxLayout;
    left->setSpacing(8);
    left->addWidget(makeLabel("FEATURED DUEL " + kMiddleDot + " NO. 02", "eyebrow"));
    left->addWidget(makeLabel(fs.title, "heroTitle"));
    auto* featuredText = makeLabel("A polished collision of strategy, timing and gravity.", "muted");
    featuredText->setWordWrap(true);
    left->addWidget(featuredText);

    auto* chips = new QHBoxLayout;
    chips->setSpacing(8);
    chips->addWidget(makeLabel("6 " + kTimes + " 7 BOARD", "chip"));
    chips->addWidget(makeLabel("GRAVITY PLAY", "chip"));
    chips->addStretch();
    left->addLayout(chips);
    left->addSpacing(6);

    auto* enter = new QPushButton("Enter the arena  " + kArrowRight);
    enter->setProperty("role", "gold");
    enter->setCursor(Qt::PointingHandCursor);
    enter->setFixedWidth(190);
    connect(enter, &QPushButton::clicked, this, [this, featuredIndex] { emit gameRequested(featuredIndex); });
    left->addWidget(enter);
    left->addStretch();
    fl->addLayout(left, 1);

    auto* preview = new BoardWidget;
    preview->setLayoutSpec(3, 3, BoardShape::Rectangle);
    preview->setInteractive(false);
    preview->setFixedSize(170, 170);
    preview->setCell(0, 0, "X");
    preview->setCell(0, 1, "O");
    preview->setCell(1, 1, "X");
    preview->setCell(2, 0, "X");
    preview->setCell(2, 2, "O");
    fl->addWidget(preview, 0, Qt::AlignVCenter);
    lay->addWidget(featured);

    // collection grid
    lay->addSpacing(6);
    auto* heading = new QHBoxLayout;
    heading->addWidget(makeLabel(QString("THE COLLECTION " + kMiddleDot + " %1 GAMES").arg(catalog.size()), "eyebrow"));
    heading->addStretch();
    heading->addWidget(makeLabel("CHOOSE YOUR BATTLEFIELD", "muted"));
    lay->addLayout(heading);

    auto* grid = new QGridLayout;
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(14);
    const int columns = 4;
    for (int c = 0; c < columns; ++c) grid->setColumnStretch(c, 1);
    for (int i = 0; i < catalog.size(); ++i) {
        auto* card = new GameCard(i, catalog[i]);
        connect(card, &GameCard::clicked, this, &HomePage::gameRequested);
        grid->addWidget(card, i / columns, i % columns);
    }
    lay->addLayout(grid);

    lay->addStretch();
    lay->addWidget(makeLabel("TITAN GRID " + kMiddleDot + " A GAME SUITE " + kMiddleDot + " CS213 ASSIGNMENT 3", "muted"));
}
