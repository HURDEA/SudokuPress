#include "core/DifficultyEstimator.h"
#include "core/SudokuSolver.h" 

namespace Core {

    Difficulty DifficultyEstimator::estimateDifficulty(SudokuGrid puzzle) {
        Difficulty currentScore = Difficulty::Easy;

        while (!isSolved(puzzle)) {
            if (applyNakedSingle(puzzle)) continue;

            if (applyHiddenSingle(puzzle)) {
                if (currentScore < Difficulty::Medium) currentScore = Difficulty::Medium;
                continue;
            }
            return Difficulty::Expert;
        }
        return currentScore;
    }

    bool DifficultyEstimator::applyNakedSingle(SudokuGrid& grid) {
        SudokuSolver solver;
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                if (grid[r][c] == 0) {
                    int possibleCount = 0, lastPossible = 0;
                    for (int num = 1; num <= 9; ++num) {
                        if (solver.isValid(grid, r, c, num)) {
                            possibleCount++;
                            lastPossible = num;
                        }
                    }
                    if (possibleCount == 1) {
                        grid[r][c] = lastPossible;
                        return true;
                    }
                }
            }
        }
        return false;
    }

    bool DifficultyEstimator::applyHiddenSingle(SudokuGrid& grid) {
        SudokuSolver solver;
        for (int num = 1; num <= 9; ++num) {
            for (int r = 0; r < 9; ++r) {
                int possibleCount = 0, lastCol = -1;
                for (int c = 0; c < 9; ++c) {
                    if (grid[r][c] == 0 && solver.isValid(grid, r, c, num)) {
                        possibleCount++;
                        lastCol = c;
                    }
                }
                if (possibleCount == 1) {
                    grid[r][lastCol] = num;
                    return true;
                }
            }

            for (int c = 0; c < 9; ++c) {
                int possibleCount = 0, lastRow = -1;
                for (int r = 0; r < 9; ++r) {
                    if (grid[r][c] == 0 && solver.isValid(grid, r, c, num)) {
                        possibleCount++;
                        lastRow = r;
                    }
                }
                if (possibleCount == 1) {
                    grid[lastRow][c] = num;
                    return true;
                }
            }

            for (int block = 0; block < 9; ++block) {
                int startRow = (block / 3) * 3;
                int startCol = (block % 3) * 3;
                int possibleCount = 0, lastR = -1, lastC = -1;

                for (int i = 0; i < 3; ++i) {
                    for (int j = 0; j < 3; ++j) {
                        int r = startRow + i;
                        int c = startCol + j;
                        if (grid[r][c] == 0 && solver.isValid(grid, r, c, num)) {
                            possibleCount++;
                            lastR = r;
                            lastC = c;
                        }
                    }
                }
                if (possibleCount == 1) {
                    grid[lastR][lastC] = num;
                    return true;
                }
            }
        }
        return false;
    }

    bool DifficultyEstimator::isSolved(const SudokuGrid& grid) {
        for (int i = 0; i < 9; ++i) {
            for (int j = 0; j < 9; ++j) {
                if (grid[i][j] == 0) return false;
            }
        }
        return true;
    }
}