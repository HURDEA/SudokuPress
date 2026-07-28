#pragma once
#include "core/Types.h"

namespace Core {
    class SudokuSolver {
    public:
        SudokuSolver() = default;

        bool isValidSolution(const SudokuGrid& grid);
        bool solve(SudokuGrid& grid);
        int countSolutions(SudokuGrid grid);
        bool isValid(const SudokuGrid& grid, int row, int col, int num);

    private:
        bool findBestEmptyCell(const SudokuGrid& grid, int& row, int& col);
        void countSolutionsHelper(SudokuGrid& grid, int& count);
    };
}