#pragma once
#include <QColor>
#include <QSize>
#include <QString>
#include <QTransform>
#include <QVector>
#include <QWidget>
#include "gamecatalog.h"

// One painted board used by every game: rectangular grids, the pyramid and
// the rotated diamond. It only draws cells and reports clicks. It knows
// nothing about the rules, so a controller can drive it from GameEngine.
class BoardWidget : public QWidget
{
    Q_OBJECT
public:
    enum class CellState { Normal, Hidden, Blocked };

    explicit BoardWidget(QWidget* parent = nullptr);

    void setLayoutSpec(int rows, int cols, BoardShape shape);
    void clearBoard();

    // Without a colour: "O" is drawn red, everything else blue.
    void setCell(int row, int col, const QString& text);
    void setCell(int row, int col, const QString& text, const QColor& color);
    void setCellState(int row, int col, CellState state);   // Hidden = memory game, Blocked = '#'

    void setHighlight(int row, int col);                    // gold outline (selected token)
    void clearHighlight();
    void setInteractive(bool on);

    bool isCellActive(int row, int col) const;              // false for cells outside the shape
    int rows() const { return m_rows; }
    int cols() const { return m_cols; }

    QSize sizeHint() const override { return QSize(440, 440); }
    QSize minimumSizeHint() const override { return QSize(220, 200); }

signals:
    void cellClicked(int row, int col);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QTransform boardTransform(double& cell) const;
    bool cellAt(const QPoint& pos, int& row, int& col) const;

    int m_rows = 3;
    int m_cols = 3;
    BoardShape m_shape = BoardShape::Rectangle;
    bool m_interactive = true;
    int m_hoverRow = -1, m_hoverCol = -1;
    int m_selRow = -1, m_selCol = -1;

    QVector<QVector<QString>> m_text;
    QVector<QVector<QColor>> m_color;
    QVector<QVector<CellState>> m_state;
};
