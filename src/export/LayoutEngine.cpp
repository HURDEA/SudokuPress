#include "export/LayoutEngine.h"
#include <QPen>
#include <QFont>
#include <QString>

namespace Export {

    void LayoutEngine::drawPuzzle(QPainter* painter, const Core::SudokuGrid& grid, int xOffset, int yOffset, int gridWidth, int puzzleId, bool isSolution, int solutionPage) {
        int cellSize = gridWidth / 9;

        // 1. Draw Typography (Titles and Pointers)
        int titleHeight = cellSize;
        QRect titleRect(xOffset, yOffset - titleHeight, gridWidth, titleHeight - (cellSize / 4));

        QFont titleFont("Segoe UI");
        titleFont.setPixelSize(cellSize / 2);
        titleFont.setBold(true);
        painter->setFont(titleFont);
        painter->setPen(Qt::black);

        QString mainTitle = isSolution ? QString("Solution #%1").arg(puzzleId) : QString("Sudoku #%1").arg(puzzleId);
        painter->drawText(titleRect, Qt::AlignLeft | Qt::AlignBottom, mainTitle);

        if (!isSolution && solutionPage > 0) {
            QFont pointerFont("Segoe UI");
            pointerFont.setPixelSize(cellSize / 3);
            pointerFont.setBold(false);
            pointerFont.setItalic(true);
            painter->setFont(pointerFont);
            painter->setPen(QColor("#555555"));
            painter->drawText(titleRect, Qt::AlignRight | Qt::AlignBottom, QString("Solution on page %1").arg(solutionPage));
        }

        // 2. Draw Grid Numbers
        QFont gridFont("Segoe UI");
        gridFont.setPixelSize(cellSize / 2);
        gridFont.setBold(true);
        painter->setFont(gridFont);

        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                int val = grid[r][c];
                if (val != 0) {
                    QRect cellRect(xOffset + c * cellSize, yOffset + r * cellSize, cellSize, cellSize);
                    painter->setPen(Qt::black);
                    painter->drawText(cellRect, Qt::AlignCenter, QString::number(val));
                }
            }
        }

        // 3. Draw Grid Lines
        for (int i = 0; i <= 9; ++i) {
            QPen pen(Qt::black);
            if (i % 3 == 0) {
                pen.setWidth(4);
            }
            else {
                pen.setWidth(1);
            }
            painter->setPen(pen);

            painter->drawLine(xOffset + i * cellSize, yOffset, xOffset + i * cellSize, yOffset + gridWidth);
            painter->drawLine(xOffset, yOffset + i * cellSize, xOffset + gridWidth, yOffset + i * cellSize);
        }
    }
}