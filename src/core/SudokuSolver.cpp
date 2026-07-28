#include "core/SudokuSolver.h"

namespace Core {

    bool SudokuSolver::isValidSolution(const SudokuGrid& grid) {
        for (int i = 0; i < 9; ++i) {
            int rowMask = 0, colMask = 0, gridMask = 0;
            for (int j = 0; j < 9; ++j) {
                int rowVal = grid[i][j];
                if (rowVal < 1 || rowVal > 9 || (rowMask & (1 << rowVal))) return false;
                rowMask |= (1 << rowVal);

                int colVal = grid[j][i];
                if (colVal < 1 || colVal > 9 || (colMask & (1 << colVal))) return false;
                colMask |= (1 << colVal);

                int subRow = (i / 3) * 3 + (j / 3);
                int subCol = (i % 3) * 3 + (j % 3);
                int gridVal = grid[subRow][subCol];
                if (gridVal < 1 || gridVal > 9 || (gridMask & (1 << gridVal))) return false;
                gridMask |= (1 << gridVal);
            }
        }
        return true;
    }

    bool SudokuSolver::isValid(const SudokuGrid& grid, int row, int col, int num) {
        for (int x = 0; x < 9; ++x) {
            if (grid[row][x] == num) return false;
            if (grid[x][col] == num) return false;
        }

        int startRow = row - (row % 3);
        int startCol = col - (col % 3);
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (grid[i + startRow][j + startCol] == num) return false;
            }
        }
        return true;
    }

    bool SudokuSolver::findBestEmptyCell(const SudokuGrid& grid, int& row, int& col) {
        int minCandidates = 10;
        bool foundEmptyCell = false;

        for (int i = 0; i < 9; ++i) {
            for (int j = 0; j < 9; ++j) {
                if (grid[i][j] == 0) {
                    int numCandidates = 0;
                    for (int n = 1; n <= 9; ++n) {
                        if (isValid(grid, i, j, n)) numCandidates++;
                    }

                    if (numCandidates < minCandidates) {
                        minCandidates = numCandidates;
                        row = i;
                        col = j;
                        foundEmptyCell = true;
                        if (minCandidates == 1) return true;
                    }
                }
            }
        }
        return foundEmptyCell;
    }

    bool SudokuSolver::solve(SudokuGrid& grid) {
        int row, col;
        if (!findBestEmptyCell(grid, row, col)) return true;

        for (int num = 1; num <= 9; ++num) {
            if (isValid(grid, row, col, num)) {
                grid[row][col] = num;
                if (solve(grid)) return true;
                grid[row][col] = 0;
            }
        }
        return false;
    }

    int SudokuSolver::countSolutions(SudokuGrid grid) {
        int count = 0;
        countSolutionsHelper(grid, count);
        return count;
    }

    void SudokuSolver::countSolutionsHelper(SudokuGrid& grid, int& count) {
        int row, col;
        if (!findBestEmptyCell(grid, row, col)) {
            count++;
            return;
        }

        for (int num = 1; num <= 9; ++num) {
            if (isValid(grid, row, col, num)) {
                grid[row][col] = num;
                countSolutionsHelper(grid, count);
                if (count > 1) return;
                grid[row][col] = 0;
            }
        }
    }
}