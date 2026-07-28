#include "export/PdfExporter.h"
#include "export/LayoutEngine.h"
#include <QPdfWriter>
#include <QPainter>
#include <QPageSize>
#include <QPrinter>
#include <algorithm>

namespace Export {

    void PdfExporter::drawPageFooter(QPainter* painter, int pageNumber, int pageWidth, int pageHeight) {
        QFont footerFont("Segoe UI");
        footerFont.setPixelSize(40);
        painter->setFont(footerFont);
        painter->setPen(Qt::black);

        QRect footerRect(0, pageHeight - 150, pageWidth, 100);
        painter->drawText(footerRect, Qt::AlignCenter, QString("- %1 -").arg(pageNumber));
    }

    bool PdfExporter::exportToA4(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, const QString& filePath) {
        QPdfWriter writer(filePath);
        writer.setPageSize(QPageSize(QPageSize::A4));
        writer.setResolution(300);

        QPainter painter(&writer);
        if (!painter.isActive()) return false;

        LayoutEngine layout;
        int pageWidth = writer.width();
        int pageHeight = writer.height();

        int margin = 300;
        int topOffset = 250; // Extra room for titles
        int availableWidth = pageWidth - (3 * margin);
        int availableHeight = pageHeight - (3 * margin) - (2 * topOffset) - 200; // Leave room for footer

        // Ensure the grid doesn't overflow either bounds
        int gridWidth = std::min(availableWidth / 2, availableHeight / 2);
        gridWidth -= (gridWidth % 9);

        int totalPuzzlePages = (basePuzzleCount + 3) / 4;
        int currentPage = 1;

        for (size_t i = 0; i < batch.size(); ++i) {
            bool isSolution = (static_cast<int>(i) >= basePuzzleCount);
            int puzzleId = isSolution ? (i - basePuzzleCount + 1) : (i + 1);

            if (i > 0 && i % 4 == 0) {
                drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                writer.newPage();
                currentPage++;
            }

            int posOnPage = i % 4;
            int col = posOnPage % 2;
            int row = posOnPage / 2;

            int x = margin + col * (gridWidth + margin);
            // Shift down to allow room for the title Typography
            int y = margin + topOffset + row * (gridWidth + margin + topOffset);

            int solutionPage = 0;
            if (!isSolution && basePuzzleCount < static_cast<int>(batch.size())) {
                solutionPage = totalPuzzlePages + ((puzzleId - 1) / 4) + 1;
            }

            layout.drawPuzzle(&painter, batch[i], x, y, gridWidth, puzzleId, isSolution, solutionPage);
        }

        drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
        painter.end();
        return true;
    }

    bool PdfExporter::exportToA5(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, const QString& filePath) {
        QPdfWriter writer(filePath);
        writer.setPageSize(QPageSize(QPageSize::A5));
        writer.setResolution(300);

        QPainter painter(&writer);
        if (!painter.isActive()) return false;

        LayoutEngine layout;
        int pageWidth = writer.width();
        int pageHeight = writer.height();

        int margin = 200;
        int topOffset = 200;
        int availableWidth = pageWidth - (2 * margin);
        int availableHeight = pageHeight - (3 * margin) - (2 * topOffset) - 150;

        int gridWidth = std::min(availableWidth, availableHeight / 2);
        gridWidth -= (gridWidth % 9);

        int xOffset = (pageWidth - gridWidth) / 2; // Center horizontally

        int totalPuzzlePages = (basePuzzleCount + 1) / 2;
        int currentPage = 1;

        for (size_t i = 0; i < batch.size(); ++i) {
            bool isSolution = (static_cast<int>(i) >= basePuzzleCount);
            int puzzleId = isSolution ? (i - basePuzzleCount + 1) : (i + 1);

            if (i > 0 && i % 2 == 0) {
                drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                writer.newPage();
                currentPage++;
            }

            int posOnPage = i % 2;
            int x = xOffset;
            int y = margin + topOffset + posOnPage * (gridWidth + margin + topOffset);

            int solutionPage = 0;
            if (!isSolution && basePuzzleCount < static_cast<int>(batch.size())) {
                solutionPage = totalPuzzlePages + ((puzzleId - 1) / 2) + 1;
            }

            layout.drawPuzzle(&painter, batch[i], x, y, gridWidth, puzzleId, isSolution, solutionPage);
        }

        drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
        painter.end();
        return true;
    }

    bool PdfExporter::exportToPrinter(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, QPrinter* printer, bool isA4) {
        QPainter painter(printer);
        if (!painter.isActive()) return false;

        LayoutEngine layout;
        int pageWidth = printer->width();
        int pageHeight = printer->height();
        int currentPage = 1;

        if (isA4) {
            int margin = printer->resolution();
            int topOffset = margin * 0.8;
            int availableWidth = pageWidth - (3 * margin);
            int availableHeight = pageHeight - (3 * margin) - (2 * topOffset) - margin;

            int gridWidth = std::min(availableWidth / 2, availableHeight / 2);
            gridWidth -= (gridWidth % 9);

            int totalPuzzlePages = (basePuzzleCount + 3) / 4;

            for (size_t i = 0; i < batch.size(); ++i) {
                bool isSolution = (static_cast<int>(i) >= basePuzzleCount);
                int puzzleId = isSolution ? (i - basePuzzleCount + 1) : (i + 1);

                if (i > 0 && i % 4 == 0) {
                    drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                    printer->newPage();
                    currentPage++;
                }

                int posOnPage = i % 4;
                int col = posOnPage % 2;
                int row = posOnPage / 2;

                int x = margin + col * (gridWidth + margin);
                int y = margin + topOffset + row * (gridWidth + margin + topOffset);

                int solutionPage = 0;
                if (!isSolution && basePuzzleCount < static_cast<int>(batch.size())) {
                    solutionPage = totalPuzzlePages + ((puzzleId - 1) / 4) + 1;
                }

                layout.drawPuzzle(&painter, batch[i], x, y, gridWidth, puzzleId, isSolution, solutionPage);
            }
        }
        else {
            int margin = printer->resolution() * 0.7;
            int topOffset = margin;
            int availableWidth = pageWidth - (2 * margin);
            int availableHeight = pageHeight - (3 * margin) - (2 * topOffset) - margin;

            int gridWidth = std::min(availableWidth, availableHeight / 2);
            gridWidth -= (gridWidth % 9);
            int xOffset = (pageWidth - gridWidth) / 2;

            int totalPuzzlePages = (basePuzzleCount + 1) / 2;

            for (size_t i = 0; i < batch.size(); ++i) {
                bool isSolution = (static_cast<int>(i) >= basePuzzleCount);
                int puzzleId = isSolution ? (i - basePuzzleCount + 1) : (i + 1);

                if (i > 0 && i % 2 == 0) {
                    drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                    printer->newPage();
                    currentPage++;
                }

                int posOnPage = i % 2;
                int x = xOffset;
                int y = margin + topOffset + posOnPage * (gridWidth + margin + topOffset);

                int solutionPage = 0;
                if (!isSolution && basePuzzleCount < static_cast<int>(batch.size())) {
                    solutionPage = totalPuzzlePages + ((puzzleId - 1) / 2) + 1;
                }

                layout.drawPuzzle(&painter, batch[i], x, y, gridWidth, puzzleId, isSolution, solutionPage);
            }
        }

        drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
        painter.end();
        return true;
    }
}