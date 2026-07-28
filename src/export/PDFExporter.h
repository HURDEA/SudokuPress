#pragma once
#include <QString>
#include <vector>
#include "core/Types.h"

class QPainter;
class QPrinter;

namespace Export {
    /**
     * @class PdfExporter
     * @brief Manages QPdfWriter and QPrinter to orchestrate the generation of formatted, multi-page puzzle books.
     */
    class PdfExporter {
    public:
        PdfExporter() = default;

        /**
         * @brief Generates an A4 PDF document containing 4 puzzles per page, formatted as a book.
         *
         * Complexity Analysis:
         * - Best Case (BC): Omega(P * N^2) where P is puzzle count and N is grid dimension.
         * - Worst Case (WC): O(P * N^2) linear scaling with total puzzle count (including solutions).
         * - Average Case (AC): Theta(P * N^2) constant rendering per puzzle grid.
         *
         * @param batch The flat collection of generated puzzles (and solutions if appended).
         * @param basePuzzleCount The number of actual puzzles in the batch (used to determine solution offsets).
         * @param filePath The absolute destination path for the PDF.
         * @return true If the file was written successfully.
         */
        bool exportToA4(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, const QString& filePath);

        /**
         * @brief Generates an A5 PDF document containing 2 puzzles per page, formatted as a book.
         *
         * Complexity Analysis:
         * - Best Case (BC): Omega(P * N^2)
         * - Worst Case (WC): O(P * N^2)
         * - Average Case (AC): Theta(P * N^2)
         *
         * @param batch The flat collection of generated puzzles.
         * @param basePuzzleCount The number of actual puzzles.
         * @param filePath The absolute destination path for the PDF.
         * @return true If successful.
         */
        bool exportToA5(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, const QString& filePath);

        /**
         * @brief Sends the generated puzzle book directly to a hardware printer.
         *
         * Complexity Analysis:
         * - Best Case (BC): Omega(P * N^2)
         * - Worst Case (WC): O(P * N^2)
         * - Average Case (AC): Theta(P * N^2)
         *
         * @param batch The flat collection of generated puzzles.
         * @param basePuzzleCount The number of actual puzzles.
         * @param printer The configured QPrinter hardware pointer.
         * @param isA4 Boolean flag routing to 2x2 layout if true, 1x2 layout if false.
         * @return true If spooled successfully to the print service.
         */
        bool exportToPrinter(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, QPrinter* printer, bool isA4);

    private:
        // Helper to draw centered page numbers
        void drawPageFooter(QPainter* painter, int pageNumber, int pageWidth, int pageHeight);
    };
}