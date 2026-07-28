#pragma once
#include <array>

namespace Core {
    using SudokuGrid = std::array<std::array<int, 9>, 9>;

    enum class Difficulty {
        Easy,
        Medium,
        Hard,
        Expert
    };
}