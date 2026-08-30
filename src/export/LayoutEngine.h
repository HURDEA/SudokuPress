#pragma once
#include "core/Types.h"
#include <QPainter>
#include <QString>

namespace Export {
    class LayoutEngine {
    public:
        LayoutEngine() = default;

        void drawPuzzle(QPainter* painter, const Core::SudokuGrid& grid, int xOffset, int yOffset, int gridWidth, int puzzleId, bool isSolution, int solutionPage, const QString& difficultyLabel, bool isWorksheet);
    };
}