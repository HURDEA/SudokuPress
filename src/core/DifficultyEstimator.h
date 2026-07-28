#pragma once
#include "core/Types.h"

namespace Core {
    class DifficultyEstimator {
    public:
        DifficultyEstimator() = default;
        Difficulty estimateDifficulty(SudokuGrid puzzle);

    private:
        bool applyNakedSingle(SudokuGrid& grid);
        bool applyHiddenSingle(SudokuGrid& grid);
        bool isSolved(const SudokuGrid& grid);
    };
}