#include <cassert>
#include <iostream>
#include "core/Types.h"
#include "core/SudokuSolver.h"

using namespace Core;

/**
 * @brief Tests the validation of a fully completed and mathematically correct board.
 *
 * Complexity Analysis:
 * - Best Case: \Omega(1) array initialization.
 * - Worst Case: O(N^2) where N is the grid dimension (9) to validate constraints.
 * - Average Case: \Theta(N^2) constant checking time for a fixed 9x9 layout.
 */
void test_valid_board() {
    SudokuGrid validGrid = { {
        {5, 3, 4, 6, 7, 8, 9, 1, 2},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}
    } };

    SudokuSolver solver;
    assert(solver.isValidSolution(validGrid) == true);
    std::cout << "test_valid_board passed!\n";
}

/**
 * @brief Tests the solver's ability to successfully fill a valid incomplete board.
 *
 * Complexity Analysis:
 * - Best Case: \Omega(1) if the board is already solved.
 * - Worst Case: O(9^M) where M is the number of empty cells.
 * - Average Case: \Theta(B^M) where B is the branch factor significantly reduced by the MRV heuristic.
 */
void test_solve_incomplete_board() {
    SudokuGrid solvableGrid = { {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    } };

    SudokuSolver solver;

    bool result = solver.solve(solvableGrid);
    assert(result == true);
    assert(solver.isValidSolution(solvableGrid) == true);

    std::cout << "test_solve_incomplete_board passed!\n";
}

/**
 * @brief Tests the solver's safety fallback on mathematically impossible boards.
 *
 * Complexity Analysis:
 * - Best Case: \Omega(1) fails instantly on initial constraint check.
 * - Worst Case: O(9^M) where M is the empty cells before exhausting all paths to false.
 * - Average Case: \Theta(B^M) recursive exhaustion.
 */
void test_unsolvable_board() {
    SudokuGrid brokenGrid = { {
        {5, 3, 0, 0, 7, 0, 0, 0, 5},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 0},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    } };

    SudokuSolver solver;

    bool result = solver.solve(brokenGrid);
    assert(result == false);

    std::cout << "test_unsolvable_board passed!\n";
}

extern void test_generate_easy_puzzle();
extern void test_easy_difficulty();

int main() {
    std::cout << "Running SudokuPress Core Tests...\n";

    test_valid_board();
    test_solve_incomplete_board();
    test_unsolvable_board();
    test_generate_easy_puzzle();
    test_easy_difficulty();

    std::cout << "All tests passed successfully.\n";
    return 0;
}