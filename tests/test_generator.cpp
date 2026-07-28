#include <cassert>
#include <iostream>
#include "core/Types.h"
#include "core/SudokuGenerator.h"
#include "core/SudokuSolver.h"

using namespace Core;

/**
 * @brief Ensures the procedural generation output contains numbers and is mathematically solvable.
 *
 * Complexity Analysis:
 * - Best Case: \Omega(1) for array iteration checks.
 * - Worst Case: O(9^{81}) during solver validation phase.
 * - Average Case: \Theta(N^2) for empty cell scan plus \Theta(B^M) for validation.
 */
void test_generate_easy_puzzle() {
    SudokuGenerator generator;
    SudokuSolver solver;

    SudokuGrid puzzle = generator.generatePuzzle(Difficulty::Easy);

    bool hasNumbers = false;
    for (const auto& row : puzzle) {
        for (int cell : row) {
            if (cell != 0) {
                hasNumbers = true;
                break;
            }
        }
    }
    assert(hasNumbers == true);

    assert(solver.solve(puzzle) == true);

    std::cout << "test_generate_easy_puzzle passed!\n";
}