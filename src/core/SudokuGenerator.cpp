#include "core/SudokuGenerator.h"
#include "core/SudokuSolver.h"
#include <random>
#include <algorithm>
#include <vector>

namespace Core {

    SudokuGrid SudokuGenerator::generatePuzzle(Difficulty difficulty) {
        SudokuGrid grid = {};
        SudokuSolver solver;

        std::random_device rd;
        std::mt19937 rng(rd());

        std::vector<int> baseRow = { 1, 2, 3, 4, 5, 6, 7, 8, 9 };
        std::shuffle(baseRow.begin(), baseRow.end(), rng);

        for (int i = 0; i < 9; ++i) {
            grid[0][i] = baseRow[i];
        }

        solver.solve(grid);

        int cellsToRemove = 0;
        switch (difficulty) {
        case Difficulty::Easy:   cellsToRemove = 40; break;
        case Difficulty::Medium: cellsToRemove = 50; break;
        case Difficulty::Hard:   cellsToRemove = 56; break;
        case Difficulty::Expert: cellsToRemove = 60; break;
        }

        std::vector<std::pair<int, int>> positions;
        for (int r = 0; r < 9; ++r) {
            for (int c = 0; c < 9; ++c) {
                positions.push_back({ r, c });
            }
        }
        std::shuffle(positions.begin(), positions.end(), rng);

        int removed = 0;
        for (const auto& pos : positions) {
            if (removed >= cellsToRemove) break;

            int r = pos.first;
            int c = pos.second;
            int backup = grid[r][c];

            grid[r][c] = 0;

            if (solver.countSolutions(grid) > 1) {
                grid[r][c] = backup;
            }
            else {
                removed++;
            }
        }

        return grid;
    }
}