#pragma once
#include <QString>
#include <vector>
#include "core/Types.h"

class QPainter;
class QPrinter;

namespace Export {
    class PdfExporter {
    public:
        PdfExporter() = default;

        bool exportToA4(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, const QString& filePath, const QString& diffLabel, bool isWorksheet);
        bool exportToA5(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, const QString& filePath, const QString& diffLabel, bool isWorksheet);
        bool exportToPrinter(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, QPrinter* printer, bool isA4, const QString& diffLabel, bool isWorksheet);

    private:
        void drawPageFooter(QPainter* painter, int pageNumber, int pageWidth, int pageHeight);
        void drawTitlePage(QPainter* painter, int pageWidth, int pageHeight);
        void drawTableOfContents(QPainter* painter, int pageWidth, int pageHeight, int puzzleStartPage, int solutionStartPage);
        void drawEndingPage(QPainter* painter, int pageWidth, int pageHeight);
        void drawHowToPlayPage(QPainter* painter, int pageWidth, int pageHeight);
    };
}