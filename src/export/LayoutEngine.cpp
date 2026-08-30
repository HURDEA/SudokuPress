#include "export/LayoutEngine.h"
#include <QPen>
#include <QFont>
#include <QString>
#include <QPaintDevice>

namespace Export {

    void LayoutEngine::drawPuzzle(QPainter* painter, const Core::SudokuGrid& grid, int xOffset, int yOffset, int gridWidth, int puzzleId, bool isSolution, int solutionPage, const QString& difficultyLabel, bool isWorksheet) {
        int cellSize = gridWidth / 9;

        double dpiY = painter->device()->logicalDpiY();
        auto pt = [dpiY](double pixels) { return (pixels * 72.0) / dpiY; };

        int titleHeight = cellSize;
        QRect titleRect(xOffset, yOffset - titleHeight, gridWidth, titleHeight - (cellSize / 4));

        QFont titleFont("Segoe UI");
        titleFont.setPointSizeF(pt(cellSize * 0.4));
        titleFont.setBold(true);
        painter->setFont(titleFont);
        painter->setPen(Qt::black);

        QString mainTitle = isSolution ? QString("Soluția #%1").arg(puzzleId) : QString("Sudoku #%1").arg(puzzleId);
        painter->drawText(titleRect, Qt::AlignLeft | Qt::AlignBottom, mainTitle);

        if (!isSolution && solutionPage > 0) {
            QFont pointerFont("Segoe UI");
            pointerFont.setPointSizeF(pt(cellSize * 0.25));
            pointerFont.setItalic(true);
            painter->setFont(pointerFont);
            painter->setPen(QColor("#555555"));
            painter->drawText(titleRect, Qt::AlignRight | Qt::AlignBottom, QString("Soluția la pag. %1").arg(solutionPage));
        }

        if (!isSolution) {
            QFont diffFont("Segoe UI");
            diffFont.setPointSizeF(pt(cellSize * 0.2));
            painter->setFont(diffFont);
            painter->setPen(QColor("#777777"));
            painter->drawText(titleRect, Qt::AlignLeft | Qt::AlignTop, QString("Dificultate: %1").arg(difficultyLabel));
        }

        if (isWorksheet && !isSolution) {
            QFont workFont("Segoe UI");
            workFont.setPointSizeF(pt(cellSize * 0.25));
            painter->setFont(workFont);
            painter->setPen(Qt::black);

            int workY = yOffset - titleHeight - (cellSize * 0.6);
            QRect workRect(xOffset, workY, gridWidth, cellSize / 2);

            painter->drawText(workRect, Qt::AlignLeft | Qt::AlignBottom, "Nume: ___________________");
            painter->drawText(workRect, Qt::AlignRight | Qt::AlignBottom, "Data: ____________");
        }

        QFont gridFont("Segoe UI");
        gridFont.setPointSizeF(pt(cellSize * 0.55));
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