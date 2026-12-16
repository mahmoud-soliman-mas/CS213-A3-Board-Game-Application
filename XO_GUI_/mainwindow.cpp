#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "gamecatalog.h"
#include "game7controller.h"
#include "gamepage.h"
#include "homepage.h"
#include "theme.h"

#include <QDateTime>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QStackedWidget>
#include <QStyle>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Titan Grid");
    setMinimumSize(1100, 720);
    setStyleSheet(theme::styleSheet());

    buildUi();      // top bar + page stack (replaces the missing .ui widgets)
    buildPages();

    connect(m_btnPlay, &QPushButton::clicked, this, [this] {
        if (m_lastGame >= 0) openGame(m_lastGame);
        else showLibrary();
    });
    connect(m_btnLibrary, &QPushButton::clicked, this, &MainWindow::showLibrary);
    connect(m_btnHistory, &QPushButton::clicked, this, &MainWindow::showHistory);

    showLibrary();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::buildUi()
{
    // This replaces whatever central widget mainwindow.ui created.
    auto *central = new QWidget;
    central->setObjectName("centralwidget");
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // ---- top bar ----
    auto *topBar = new QFrame;
    topBar->setObjectName("navBar");
    auto *bar = new QHBoxLayout(topBar);
    bar->setContentsMargins(24, 12, 24, 12);
    bar->setSpacing(8);

    m_brandLabel = new QLabel;
    m_brandLabel->setObjectName("brandLabel");
    m_brandLabel->setText(QString(QChar(0x25C6)) + "  TITAN GRID");

    m_btnPlay    = new QPushButton("Play");
    m_btnLibrary = new QPushButton("Library");
    m_btnHistory = new QPushButton("History");

    const QList<QPushButton *> navButtons = { m_btnPlay, m_btnLibrary, m_btnHistory };
    for (QPushButton *b : navButtons) {
        b->setProperty("role", "nav");
        b->setFlat(true);
        b->setCursor(Qt::PointingHandCursor);
    }

    bar->addWidget(m_brandLabel);
    bar->addStretch(1);
    bar->addWidget(m_btnPlay);
    bar->addWidget(m_btnLibrary);
    bar->addWidget(m_btnHistory);

    // ---- page stack ----
    m_stack = new QStackedWidget;
    m_stack->setObjectName("stack");

    root->addWidget(topBar);
    root->addWidget(m_stack, 1);

    setCentralWidget(central);
}

void MainWindow::buildPages()
{
    // 0: collection home
    m_home = new HomePage;
    m_stack->addWidget(m_home);
    connect(m_home, &HomePage::gameRequested, this, &MainWindow::openGame);

    // 1..N: one page per game.
    // Game controllers (GameEngine + board + players) will be attached here
    // later by connecting the page signals: cellClicked, choiceSelected,
    // undoRequested, pauseToggled.
    const auto &catalog = gameCatalog();
    for (int i = 0; i < catalog.size(); ++i) {
        auto *page = new GamePage(catalog[i]);
        m_stack->addWidget(page);
        m_games.push_back(page);

        // Attach the game logic. Game 7 is wired; the others come next.
        if (catalog[i].number == 7) {
            auto *ctl = new Game7Controller(page, this);
            connect(ctl, &Game7Controller::matchFinished,
                    this, &MainWindow::addHistoryEntry);
        }
    }

    // N+1: match history
    auto *history = new QWidget;
    history->setObjectName("page");
    auto *lay = new QVBoxLayout(history);
    lay->setContentsMargins(40, 28, 40, 28);
    lay->setSpacing(12);

    auto *eyebrow = new QLabel("MATCH HISTORY");
    eyebrow->setObjectName("eyebrow");
    auto *title = new QLabel("Recent matches");
    title->setObjectName("pageTitle");
    m_historyEmpty = new QLabel("No matches played yet. Finished games will appear here.");
    m_historyEmpty->setObjectName("muted");
    m_historyList = new QListWidget;

    lay->addWidget(eyebrow);
    lay->addWidget(title);
    lay->addWidget(m_historyEmpty);
    lay->addWidget(m_historyList, 1);
    m_stack->addWidget(history);
}

void MainWindow::setActiveNav(QPushButton *active)
{
    const QList<QPushButton *> navButtons = { m_btnPlay, m_btnLibrary, m_btnHistory };
    for (QPushButton *b : navButtons) {
        b->setProperty("active", b == active);
        b->style()->unpolish(b);
        b->style()->polish(b);
    }
}

void MainWindow::showLibrary()
{
    m_stack->setCurrentIndex(0);
    setActiveNav(m_btnLibrary);
}

void MainWindow::openGame(int index)
{
    if (index < 0 || index >= m_games.size()) return;
    m_lastGame = index;
    m_stack->setCurrentIndex(1 + index);
    setActiveNav(m_btnPlay);
}

void MainWindow::showHistory()
{
    m_stack->setCurrentIndex(1 + m_games.size());
    setActiveNav(m_btnHistory);
}

void MainWindow::addHistoryEntry(const QString &text)
{
    m_historyEmpty->hide();
    const QString stamp = QDateTime::currentDateTime().toString("dd MMM  hh:mm");
    m_historyList->insertItem(0, stamp + "   " + text);
}