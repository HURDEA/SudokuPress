#pragma once
#include "core/Types.h"

namespace Core {
    /**
     * @class SudokuGenerator
     * @brief Handles the procedural generation of unique Sudoku puzzles.
     */
    class SudokuGenerator {
    public:
        SudokuGenerator() = default;

        /**
         * @brief Generates a complete, unique puzzle matching the requested difficulty.
         *
         * Complexity Analysis:
         * - Best Case: \Omega(1) for initial seed setup operations.
         * - Worst Case: O(9^{81}) if the underlying solver hits the worst-case recursive branching limit during uniqueness verification.
         * - Average Case: \Theta(C \cdot 9^B) where C is the number of cells to remove and B is the average branch factor during verification.
         *
         * @param difficulty The desired difficulty tier.
         * @return SudokuGrid A valid 9x9 grid with exactly one mathematical solution.
         */
        SudokuGrid generatePuzzle(Difficulty difficulty);
    };
}