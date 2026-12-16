#pragma once
#include <QFrame>
#include <QWidget>
#include "gamecatalog.h"

// Clickable card of the "collection" grid.
class GameCard : public QFrame
{
    Q_OBJECT
public:
    GameCard(int index, const GameSpec& spec, QWidget* parent = nullptr);

signals:
    void clicked(int index);

protected:
    void mousePressEvent(QMouseEvent* event) override;

private:
    int m_index;
};

// "Collection home": featured game + grid with all the games.
class HomePage : public QWidget
{
    Q_OBJECT
public:
    explicit HomePage(QWidget* parent = nullptr);

signals:
    void gameRequested(int index);   // index inside gameCatalog()
};
