# SudokuPress

A modern, high-performance C++20 desktop utility designed for generating, rendering, and exporting production-ready Sudoku puzzle books. 

Built with Qt6, SudokuPress utilizes a custom mathematical constraint-satisfaction engine to procedurally generate unique Sudoku boards, assess their human-solving difficulty, and compile them into formatted A4 or A5 PDF documents.

## Core Architecture

The application enforces a strict separation of concerns, isolating pure algorithmic logic from the presentation layer:

*   **SudokuSolver**: Implements a highly optimized recursive backtracking algorithm paired with a Minimum Remaining Values (MRV) heuristic to instantly validate grids and calculate solution counts.
*   **DifficultyEstimator**: Evaluates boards by attempting to solve them using human-mimicking algorithms (Naked Singles, Hidden Singles) to accurately grade the logic required for completion.
*   **SudokuGenerator**: Randomizes seeds and systematically excavates fully solved boards, continuously cross-referencing the solver to guarantee every generated puzzle possesses exactly one unique mathematical solution.
*   **LayoutEngine & PdfExporter**: Decoupled rendering layers utilizing QPainter and QPdfWriter to handle precise spatial mathematics, typography, and pagination for physical printing.

## Features

*   **Algorithmic Generation**: Infinitely generates unique puzzles across four distinct difficulty tiers (Easy, Medium, Hard, Expert).
*   **Live Preview Workspace**: Dynamic Qt-based UI allowing users to visualize generation settings in real-time.
*   **Batch Processing**: Instantly generates hundreds of puzzles in a single operation.
*   **PDF Publishing**: Exports perfectly formatted puzzle books with customizable layouts (4 puzzles per A4 page, 2 puzzles per A5 page).
*   **Solution Booklets**: Automatically computes and appends formatted answer keys to the end of the document.
*   **Direct Hardware Printing**: Native OS spooling integration via QPrinter for immediate physical output.

## Build Instructions

This project utilizes CMake for cross-platform build configuration.

### Prerequisites
*   C++20 compliant compiler (MSVC, GCC, or Clang)
*   CMake 3.16 or higher
*   Qt6 (Core, Gui, Widgets, PrintSupport)

### Compilation
1. Clone the repository:
   `git clone https://github.com/yourusername/SudokuPress.git`
2. Navigate to the project directory:
   `cd SudokuPress`
3. Generate the build system:
   `cmake -B build -S .`
4. Compile the application (Release mode recommended):
   `cmake --build build --config Release`

## Testing

The core mathematical engine is fully covered by an automated Test-Driven Development (TDD) suite. To verify the integrity of the solver and generator algorithms, compile and run the `SudokuPress_Tests` target included in the CMake configuration.