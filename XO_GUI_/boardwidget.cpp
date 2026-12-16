#include "boardwidget.h"

#include <QMouseEvent>
#include <QPainter>
#include <algorithm>
#include <cmath>

namespace {
const QColor kTile(0x14, 0x1E, 0x36);
const QColor kTileHover(0x1C, 0x2A, 0x48);
const QColor kTileEdge(0x26, 0x32, 0x4D);
const QColor kFrameFill(0x0E, 0x16, 0x28);
const QColor kFrameEdge(0x6B, 0x5A, 0x2E);
const QColor kGold(0xC9, 0xA2, 0x4B);
const QColor kBlue(0x4C, 0x9A, 0xFF);
const QColor kRed(0xFF, 0x5C, 0x7A);
const QColor kMuted(0x8A, 0x93, 0xAB);
}

BoardWidget::BoardWidget(QWidget* parent) : QWidget(parent)
{
    setMouseTracking(true);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    clearBoard();
}

void BoardWidget::setLayoutSpec(int rows, int cols, BoardShape shape)
{
    m_rows = rows;
    m_cols = cols;
    m_shape = shape;
    clearBoard();
}

void BoardWidget::clearBoard()
{
    m_text  = QVector<QVector<QString>>(m_rows, QVector<QString>(m_cols));
    m_color = QVector<QVector<QColor>>(m_rows, QVector<QColor>(m_cols));
    m_state = QVector<QVector<CellState>>(m_rows, QVector<CellState>(m_cols, CellState::Normal));
    m_selRow = m_selCol = -1;
    update();
}

void BoardWidget::setCell(int row, int col, const QString& text)
{
    setCell(row, col, text, QColor());   // invalid colour = automatic
}

void BoardWidget::setCell(int row, int col, const QString& text, const QColor& color)
{
    if (row < 0 || row >= m_rows || col < 0 || col >= m_cols) return;
    m_text[row][col] = text;
    m_color[row][col] = color;
    update();
}

void BoardWidget::setCellState(int row, int col, CellState state)
{
    if (row < 0 || row >= m_rows || col < 0 || col >= m_cols) return;
    m_state[row][col] = state;
    update();
}

void BoardWidget::setHighlight(int row, int col) { m_selRow = row; m_selCol = col; update(); }
void BoardWidget::clearHighlight() { m_selRow = m_selCol = -1; update(); }
void BoardWidget::setInteractive(bool on) { m_interactive = on; update(); }

bool BoardWidget::isCellActive(int row, int col) const
{
    if (row < 0 || row >= m_rows || col < 0 || col >= m_cols) return false;
    if (m_shape == BoardShape::Pyramid)   // row r holds the columns within r of the centre
        return std::fabs(col - (m_cols - 1) / 2.0) <= row + 1e-9;
    return true;
}

// Maps "board space" (one unit = one cell edge) to widget pixels.
// The diamond is the same grid rotated by 45 degrees.
QTransform BoardWidget::boardTransform(double& cell) const
{
    const double pad = 16.0;
    const double aw = std::max(10.0, width() - 2 * pad);
    const double ah = std::max(10.0, height() - 2 * pad);
    const bool rotated = (m_shape == BoardShape::Diamond);

    if (rotated)
        cell = std::min(aw, ah) * std::sqrt(2.0) / (m_rows + m_cols);
    else
        cell = std::min(aw / m_cols, ah / m_rows);
    cell = std::min(cell, 96.0);

    const double w = m_cols * cell;
    const double h = m_rows * cell;

    QTransform t;
    t.translate(width() / 2.0, height() / 2.0);
    if (rotated) t.rotate(45);
    t.translate(-w / 2.0, -h / 2.0);
    return t;
}

bool BoardWidget::cellAt(const QPoint& pos, int& row, int& col) const
{
    double cell = 0;
    const QTransform t = boardTransform(cell);
    bool ok = false;
    const QTransform inv = t.inverted(&ok);
    if (!ok || cell <= 0) return false;

    const QPointF p = inv.map(QPointF(pos));
    col = int(std::floor(p.x() / cell));
    row = int(std::floor(p.y() / cell));
    return isCellActive(row, col);
}

void BoardWidget::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::TextAntialiasing);

    double cell = 0;
    const QTransform t = boardTransform(cell);
    const double w = m_cols * cell;
    const double h = m_rows * cell;
    const double gap = cell * 0.06;

    // 1) frame and tiles, drawn in board space (so the diamond is rotated)
    p.setTransform(t);
    p.setPen(QPen(kFrameEdge, 1.5));
    p.setBrush(kFrameFill);
    p.drawRoundedRect(QRectF(-cell * 0.12, -cell * 0.12, w + cell * 0.24, h + cell * 0.24),
                      cell * 0.14, cell * 0.14);

    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            if (!isCellActive(r, c)) continue;
            const QRectF rc(c * cell + gap, r * cell + gap, cell - 2 * gap, cell - 2 * gap);
            const bool hover = m_interactive && r == m_hoverRow && c == m_hoverCol;
            p.setPen(QPen(kTileEdge, 1));
            p.setBrush(hover ? kTileHover : kTile);
            p.drawRoundedRect(rc, cell * 0.1, cell * 0.1);

            if (r == m_selRow && c == m_selCol) {
                p.setPen(QPen(kGold, 2.5));
                p.setBrush(Qt::NoBrush);
                p.drawRoundedRect(rc, cell * 0.1, cell * 0.1);
            }
        }
    }

    // 2) symbols, drawn upright in widget space
    p.resetTransform();
    QFont f = font();
    f.setBold(true);
    f.setPixelSize(std::max(10, int(cell * 0.46)));
    p.setFont(f);

    for (int r = 0; r < m_rows; ++r) {
        for (int c = 0; c < m_cols; ++c) {
            if (!isCellActive(r, c)) continue;
            const QPointF centre = t.map(QPointF((c + 0.5) * cell, (r + 0.5) * cell));
            const QRectF box(centre.x() - cell / 2, centre.y() - cell / 2, cell, cell);

            switch (m_state[r][c]) {
            case CellState::Hidden: {            // circle with a slash
                const double rad = cell * 0.22;
                p.setPen(QPen(kMuted, 2));
                p.setBrush(Qt::NoBrush);
                p.drawEllipse(centre, rad, rad);
                p.drawLine(QPointF(centre.x() - rad * 0.7, centre.y() + rad * 0.7),
                           QPointF(centre.x() + rad * 0.7, centre.y() - rad * 0.7));
                break;
            }
            case CellState::Blocked:
                p.setPen(kMuted);
                p.drawText(box, Qt::AlignCenter, "#");
                break;
            case CellState::Normal: {
                const QString& text = m_text[r][c];
                if (text.isEmpty()) break;
                QColor col = m_color[r][c];
                if (!col.isValid()) col = (text == "O") ? kRed : kBlue;
                p.setPen(col);
                p.drawText(box, Qt::AlignCenter, text);
                break;
            }
            }
        }
    }
}

void BoardWidget::mousePressEvent(QMouseEvent* event)
{
    if (!m_interactive || event->button() != Qt::LeftButton) return;
    int r = 0, c = 0;
    if (cellAt(event->pos(), r, c)) emit cellClicked(r, c);
}

void BoardWidget::mouseMoveEvent(QMouseEvent* event)
{
    int r = -1, c = -1;
    if (!cellAt(event->pos(), r, c)) { r = -1; c = -1; }
    if (r != m_hoverRow || c != m_hoverCol) {
        m_hoverRow = r;
        m_hoverCol = c;
        setCursor((m_interactive && r >= 0) ? Qt::PointingHandCursor : Qt::ArrowCursor);
        update();
    }
}

void BoardWidget::leaveEvent(QEvent*)
{
    m_hoverRow = m_hoverCol = -1;
    update();
}
