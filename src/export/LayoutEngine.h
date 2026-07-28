#pragma once
#include "core/Types.h"
#include <QPainter>

namespace Export {
    /**
     * @class LayoutEngine
     * @brief Handles the spatial mathematics and rendering of Sudoku grids and book typography onto arbitrary paint devices.
     */
    class LayoutEngine {
    public:
        LayoutEngine() = default;

        /**
         * @brief Renders a single Sudoku grid with associated titles, solution pointers, and margins.
         *
         * Complexity Analysis:
         * - Best Case (BC): Omega(N^2) where N is the grid dimension (9).
         * - Worst Case (WC): O(N^2) bounded by the nested loops drawing the 81 cells and text layout calls.
         * - Average Case (AC): Theta(N^2) constant cell, line, and typography rendering overhead.
         *
         * @param painter The active QPainter instance bound to the PDF or printer.
         * @param grid The mathematical puzzle data to render.
         * @param xOffset X-coordinate for the top-left corner of the grid itself.
         * @param yOffset Y-coordinate for the top-left corner of the grid itself.
         * @param gridWidth The total width and height of the grid.
         * @param puzzleId The numerical identifier of the puzzle (e.g., Puzzle #1).
         * @param isSolution Boolean flag altering the title format to indicate an answer key.
         * @param solutionPage The physical page number where the solution is located (0 if omitted).
         */
        void drawPuzzle(QPainter* painter, const Core::SudokuGrid& grid, int xOffset, int yOffset, int gridWidth, int puzzleId, bool isSolution, int solutionPage);
    };
}