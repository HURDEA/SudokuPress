#include <cassert>
#include <iostream>
#include "core/Types.h"
#include "core/DifficultyEstimator.h"

using namespace Core;

/**
 * @brief Asserts the estimator correctly classifies a board built solely on Naked Single techniques.
 *
 * Complexity Analysis:
 * - Best Case: \Omega(1) assignment.
 * - Worst Case: O(N^2) evaluation loop over all grid cells.
 * - Average Case: \Theta(N^2) scanning complexity over a fixed size grid.
 */
void test_easy_difficulty() {
    SudokuGrid easyGrid = { {
        {5, 3, 4, 6, 7, 8, 9, 1, 0},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}
    } };

    DifficultyEstimator estimator;
    Difficulty result = estimator.estimateDifficulty(easyGrid);

    assert(result == Difficulty::Easy);
    std::cout << "test_easy_difficulty passed!\n";
}