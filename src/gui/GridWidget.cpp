#include "gui/GridWidget.h"
#include <QPainter>
#include <QPen>

GridWidget::GridWidget(QWidget* parent) : QWidget(parent) {
    for (auto& row : m_grid) {
        row.fill(0);
    }
    // Ensures the widget takes up as much space as the layout allows
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setMinimumSize(400, 400);
}

void GridWidget::setGrid(const Core::SudokuGrid& newGrid) {
    m_grid = newGrid;
    update();
}

void GridWidget::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Paint the custom background color from our theme over the entire widget area
    painter.fillRect(rect(), QColor("#3B4252"));

    // Calculate maximum safe drawing area ensuring a perfect square aspect ratio
    int margin = 20;
    int availableSize = qMin(width(), height()) - (2 * margin);
    if (availableSize <= 0) return;

    // Recalculate boardSize to ensure it is perfectly divisible by 9 
    // to avoid integer division rendering gaps.
    int cellSize = availableSize / 9;
    int boardSize = cellSize * 9;

    int startX = (width() - boardSize) / 2;
    int startY = (height() - boardSize) / 2;

    // Draw the white backing for the paper
    painter.fillRect(startX, startY, boardSize, boardSize, Qt::white);

    // Draw the numbers
    for (int r = 0; r < 9; ++r) {
        for (int c = 0; c < 9; ++c) {
            int val = m_grid[r][c];
            if (val != 0) {
                QRect cellRect(startX + c * cellSize, startY + r * cellSize, cellSize, cellSize);
                painter.setFont(QFont("Segoe UI", cellSize / 2, QFont::Bold));
                painter.setPen(QColor("#2E3440")); // Dark Nord color for text
                painter.drawText(cellRect, Qt::AlignCenter, QString::number(val));
            }
        }
    }

    // Draw the grid lines
    for (int i = 0; i <= 9; ++i) {
        QPen pen(QColor("#2E3440"));
        if (i % 3 == 0) {
            pen.setWidth(4); // Thicker lines for block delimiters
        }
        else {
            pen.setWidth(1);
        }
        painter.setPen(pen);

        // Vertical lines
        painter.drawLine(startX + i * cellSize, startY, startX + i * cellSize, startY + boardSize);
        // Horizontal lines
        painter.drawLine(startX, startY + i * cellSize, startX + boardSize, startY + i * cellSize);
    }
}