#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QVector>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class QLabel;
class QListWidget;
class QPushButton;
class QStackedWidget;
class GamePage;
class HomePage;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // Call this when a match finishes, e.g. addHistoryEntry("Game 7: X won")
    void addHistoryEntry(const QString &text);

private slots:
    void showLibrary();
    void openGame(int index);
    void showHistory();

private:
    void buildUi();
    void buildPages();
    void setActiveNav(QPushButton *active);

    Ui::MainWindow *ui;

    // Widgets created in code (not in mainwindow.ui)
    QLabel         *m_brandLabel   = nullptr;
    QPushButton    *m_btnPlay      = nullptr;
    QPushButton    *m_btnLibrary   = nullptr;
    QPushButton    *m_btnHistory   = nullptr;
    QStackedWidget *m_stack        = nullptr;

    HomePage            *m_home         = nullptr;
    QVector<GamePage *>  m_games;
    QLabel              *m_historyEmpty = nullptr;
    QListWidget         *m_historyList  = nullptr;
    int                  m_lastGame     = -1;
};

#endif // MAINWINDOW_H