#include "export/PdfExporter.h"
#include "export/LayoutEngine.h"
#include <QPdfWriter>
#include <QPainter>
#include <QPageSize>
#include <QPrinter>
#include <QPaintDevice>
#include <algorithm>

namespace Export {

    void PdfExporter::drawHowToPlayPage(QPainter* painter, int pageWidth, int pageHeight) {
        int margin = pageWidth / 10;
        double dpiY = painter->device()->logicalDpiY();
        auto pt = [dpiY](double pixels) { return (pixels * 72.0) / dpiY; };

        painter->setPen(Qt::black);
        QFont titleFont("Segoe UI");
        titleFont.setPointSizeF(pt(margin / 1.5));
        titleFont.setWeight(QFont::Black);
        painter->setFont(titleFont);

        QRect titleRect(margin, pageHeight / 6, pageWidth - 2 * margin, margin * 2);
        painter->drawText(titleRect, Qt::AlignBottom | Qt::AlignLeft, "CUM SE JOACĂ?");

        QFont textFont("Segoe UI");
        textFont.setPointSizeF(pt(margin / 3.0));
        painter->setFont(textFont);

        QString rules =
            "Sudoku este un joc de deducție logică. Nu necesită calcule matematice complexe, "
            "ci doar atenție și răbdare. Scopul este să completați grila goală respectând "
            "trei reguli fundamentale:\n\n"
            "1. Fiecare rând orizontal trebuie să conțină toate cifrele de la 1 la 9, fără a se repeta.\n\n"
            "2. Fiecare coloană verticală trebuie să conțină toate cifrele de la 1 la 9, fără a se repeta.\n\n"
            "3. Fiecare bloc de 3x3 celule (delimitat de liniile îngroșate) trebuie să conțină "
            "toate cifrele de la 1 la 9, fără a se repeta.\n\n"
            "Folosiți un creion pentru a putea corecta eventualele greșeli. Mult succes!";

        QRect textRect(margin, titleRect.bottom() + (margin / 2), pageWidth - 2 * margin, pageHeight / 2);
        painter->drawText(textRect, Qt::AlignTop | Qt::AlignLeft | Qt::TextWordWrap, rules);
    }

    void PdfExporter::drawTitlePage(QPainter* painter, int pageWidth, int pageHeight) {
        int margin = pageWidth / 12;
        double dpiY = painter->device()->logicalDpiY();
        auto pt = [dpiY](double pixels) { return (pixels * 72.0) / dpiY; };

        QPen thickPen(Qt::black, 8);
        painter->setPen(thickPen);
        painter->drawRect(margin, margin, pageWidth - 2 * margin, pageHeight - 2 * margin);

        QPen thinPen(Qt::black, 2);
        painter->setPen(thinPen);
        painter->drawRect(margin + 15, margin + 15, pageWidth - 2 * margin - 30, pageHeight - 2 * margin - 30);

        painter->setPen(Qt::black);
        QFont titleFont("Segoe UI");
        titleFont.setPointSizeF(pt(pageWidth / 8.0));
        titleFont.setWeight(QFont::Black);
        painter->setFont(titleFont);

        QRect titleRect(margin, pageHeight / 4, pageWidth - 2 * margin, pageWidth / 5);
        painter->drawText(titleRect, Qt::AlignCenter | Qt::TextWordWrap, "SUDOKU");

        QFont subFont("Segoe UI");
        subFont.setPointSizeF(pt(pageWidth / 25.0));
        subFont.setBold(true);
        painter->setFont(subFont);

        QRect subRect(margin, titleRect.bottom(), pageWidth - 2 * margin, pageWidth / 10);
        painter->drawText(subRect, Qt::AlignTop | Qt::AlignHCenter, "EDIȚIE SPECIALĂ");

        int lineY = subRect.bottom() + (pageWidth / 20);
        painter->drawLine(pageWidth / 3, lineY, (pageWidth * 2) / 3, lineY);

        QFont footerFont("Segoe UI");
        footerFont.setPointSizeF(pt(pageWidth / 60.0));
        footerFont.setItalic(true);
        painter->setFont(footerFont);

        QRect footerRect(margin, pageHeight - margin - (pageWidth / 10), pageWidth - 2 * margin, pageWidth / 12);
        painter->drawText(footerRect, Qt::AlignBottom | Qt::AlignHCenter, "Generat automat de SudokuPress v1.2");
    }

    void PdfExporter::drawTableOfContents(QPainter* painter, int pageWidth, int pageHeight, int puzzleStartPage, int solutionStartPage) {
        int margin = pageWidth / 10;
        double dpiY = painter->device()->logicalDpiY();
        auto pt = [dpiY](double pixels) { return (pixels * 72.0) / dpiY; };

        QRect headerRect(margin, margin * 2, pageWidth - 2 * margin, margin);
        painter->fillRect(headerRect, Qt::black);

        painter->setPen(Qt::white);
        QFont titleFont("Segoe UI");
        titleFont.setPointSizeF(pt(margin / 2.0));
        titleFont.setBold(true);
        painter->setFont(titleFont);
        painter->drawText(headerRect, Qt::AlignCenter, "C U P R I N S");

        painter->setPen(Qt::black);
        QFont itemFont("Segoe UI");
        itemFont.setPointSizeF(pt(margin / 3.5));
        itemFont.setBold(true);
        painter->setFont(itemFont);

        int yPos = headerRect.bottom() + margin;
        int rowHeight = margin;

        painter->drawText(QRect(margin, yPos, (pageWidth - 2 * margin) / 2, rowHeight), Qt::AlignLeft | Qt::AlignVCenter, "Tabele Sudoku");
        painter->drawText(QRect(pageWidth / 2, yPos, (pageWidth - 2 * margin) / 2, rowHeight), Qt::AlignRight | Qt::AlignVCenter, QString("Pagina %1").arg(puzzleStartPage));
        painter->setPen(QPen(Qt::gray, 2, Qt::DotLine));
        painter->drawLine(margin, yPos + rowHeight, pageWidth - margin, yPos + rowHeight);

        if (solutionStartPage > 0) {
            yPos += (rowHeight * 2.0);
            painter->setPen(Qt::black);
            painter->drawText(QRect(margin, yPos, (pageWidth - 2 * margin) / 2, rowHeight), Qt::AlignLeft | Qt::AlignVCenter, "Soluții & Explicații");
            painter->drawText(QRect(pageWidth / 2, yPos, (pageWidth - 2 * margin) / 2, rowHeight), Qt::AlignRight | Qt::AlignVCenter, QString("Pagina %1").arg(solutionStartPage));
            painter->setPen(QPen(Qt::gray, 2, Qt::DotLine));
            painter->drawLine(margin, yPos + rowHeight, pageWidth - margin, yPos + rowHeight);
        }
    }

    void PdfExporter::drawEndingPage(QPainter* painter, int pageWidth, int pageHeight) {
        int margin = pageWidth / 10;
        double dpiY = painter->device()->logicalDpiY();
        auto pt = [dpiY](double pixels) { return (pixels * 72.0) / dpiY; };
        painter->setPen(Qt::black);

        QFont titleFont("Segoe UI");
        titleFont.setPointSizeF(pt(margin / 1.5));
        titleFont.setWeight(QFont::Black);
        painter->setFont(titleFont);

        QRect titleRect(margin, pageHeight / 3, pageWidth - 2 * margin, margin * 2);
        painter->drawText(titleRect, Qt::AlignBottom | Qt::AlignHCenter, "FELICITĂRI!");

        QFont subFont("Segoe UI");
        subFont.setPointSizeF(pt(margin / 3.0));
        painter->setFont(subFont);

        QRect msgRect(margin, titleRect.bottom() + (margin / 2), pageWidth - 2 * margin, margin * 3);
        painter->drawText(msgRect, Qt::AlignTop | Qt::AlignHCenter | Qt::TextWordWrap, "Ai completat cu succes această revistă.\nTe așteptăm cu noi provocări logice în ediția următoare!");
    }

    void PdfExporter::drawPageFooter(QPainter* painter, int pageNumber, int pageWidth, int pageHeight) {
        int margin = pageWidth / 10;
        int footerHeight = pageWidth / 20;
        int yPos = pageHeight - footerHeight - (margin / 2);
        double dpiY = painter->device()->logicalDpiY();
        auto pt = [dpiY](double pixels) { return (pixels * 72.0) / dpiY; };

        painter->setPen(QPen(Qt::gray, 2));
        painter->drawLine(margin, yPos, pageWidth - margin, yPos);

        QFont footerFont("Segoe UI");
        footerFont.setPointSizeF(pt(footerHeight / 2.5));
        footerFont.setBold(true);
        painter->setFont(footerFont);
        painter->setPen(Qt::black);

        QRect footerRect(margin, yPos, pageWidth - 2 * margin, footerHeight);
        painter->drawText(footerRect, Qt::AlignCenter, QString("Pagina %1").arg(pageNumber));
    }

    bool PdfExporter::exportToA4(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, const QString& filePath, const QString& diffLabel, bool isWorksheet) {
        if (batch.empty()) return false;
        QPdfWriter writer(filePath);
        writer.setPageSize(QPageSize(QPageSize::A4));
        writer.setResolution(300);

        QPainter painter(&writer);
        if (!painter.isActive()) return false;

        LayoutEngine layout;
        int pageWidth = writer.width();
        int pageHeight = writer.height();

        int margin = 300;
        int topOffset = 300;
        int availableWidth = pageWidth - (3 * margin);
        int availableHeight = pageHeight - (3 * margin) - (2 * topOffset) - 200;

        int gridWidth = std::min(availableWidth / 2, availableHeight / 2);
        gridWidth -= (gridWidth % 9);

        int frontMatterPages = 3;
        int totalPuzzlePages = (basePuzzleCount + 3) / 4;
        int puzzleStartPage = frontMatterPages + 1;
        int solutionStartPage = (batch.size() > static_cast<size_t>(basePuzzleCount)) ? (puzzleStartPage + totalPuzzlePages) : 0;

        drawTitlePage(&painter, pageWidth, pageHeight);
        writer.newPage();
        drawTableOfContents(&painter, pageWidth, pageHeight, puzzleStartPage, solutionStartPage);
        writer.newPage();
        drawHowToPlayPage(&painter, pageWidth, pageHeight);
        writer.newPage();

        int currentPage = puzzleStartPage;
        int itemsOnCurrentPage = 0;

        for (size_t i = 0; i < batch.size(); ++i) {
            bool isSolution = (static_cast<int>(i) >= basePuzzleCount);
            int puzzleId = isSolution ? (i - basePuzzleCount + 1) : (i + 1);

            if (i == static_cast<size_t>(basePuzzleCount) && itemsOnCurrentPage > 0) {
                drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                writer.newPage();
                currentPage++;
                itemsOnCurrentPage = 0;
            }
            else if (itemsOnCurrentPage == 4) {
                drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                writer.newPage();
                currentPage++;
                itemsOnCurrentPage = 0;
            }

            int col = itemsOnCurrentPage % 2;
            int row = itemsOnCurrentPage / 2;
            int x = margin + col * (gridWidth + margin);
            int y = margin + topOffset + row * (gridWidth + margin + topOffset);

            int solutionPage = 0;
            if (!isSolution && solutionStartPage > 0) {
                solutionPage = solutionStartPage + ((puzzleId - 1) / 4);
            }

            layout.drawPuzzle(&painter, batch[i], x, y, gridWidth, puzzleId, isSolution, solutionPage, diffLabel, isWorksheet);
            itemsOnCurrentPage++;
        }

        if (itemsOnCurrentPage > 0) {
            drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
            writer.newPage();
        }
        drawEndingPage(&painter, pageWidth, pageHeight);

        painter.end();
        return true;
    }

    bool PdfExporter::exportToA5(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, const QString& filePath, const QString& diffLabel, bool isWorksheet) {
        if (batch.empty()) return false;
        QPdfWriter writer(filePath);
        writer.setPageSize(QPageSize(QPageSize::A5));
        writer.setResolution(300);

        QPainter painter(&writer);
        if (!painter.isActive()) return false;

        LayoutEngine layout;
        int pageWidth = writer.width();
        int pageHeight = writer.height();

        int margin = 200;
        int topOffset = 250;
        int availableWidth = pageWidth - (2 * margin);
        int availableHeight = pageHeight - (3 * margin) - (2 * topOffset) - 150;

        int gridWidth = std::min(availableWidth, availableHeight / 2);
        gridWidth -= (gridWidth % 9);
        int xOffset = (pageWidth - gridWidth) / 2;

        int frontMatterPages = 3;
        int totalPuzzlePages = (basePuzzleCount + 1) / 2;
        int puzzleStartPage = frontMatterPages + 1;
        int solutionStartPage = (batch.size() > static_cast<size_t>(basePuzzleCount)) ? (puzzleStartPage + totalPuzzlePages) : 0;

        drawTitlePage(&painter, pageWidth, pageHeight);
        writer.newPage();
        drawTableOfContents(&painter, pageWidth, pageHeight, puzzleStartPage, solutionStartPage);
        writer.newPage();
        drawHowToPlayPage(&painter, pageWidth, pageHeight);
        writer.newPage();

        int currentPage = puzzleStartPage;
        int itemsOnCurrentPage = 0;

        for (size_t i = 0; i < batch.size(); ++i) {
            bool isSolution = (static_cast<int>(i) >= basePuzzleCount);
            int puzzleId = isSolution ? (i - basePuzzleCount + 1) : (i + 1);

            if (i == static_cast<size_t>(basePuzzleCount) && itemsOnCurrentPage > 0) {
                drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                writer.newPage();
                currentPage++;
                itemsOnCurrentPage = 0;
            }
            else if (itemsOnCurrentPage == 2) {
                drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                writer.newPage();
                currentPage++;
                itemsOnCurrentPage = 0;
            }

            int x = xOffset;
            int y = margin + topOffset + itemsOnCurrentPage * (gridWidth + margin + topOffset);

            int solutionPage = 0;
            if (!isSolution && solutionStartPage > 0) {
                solutionPage = solutionStartPage + ((puzzleId - 1) / 2);
            }

            layout.drawPuzzle(&painter, batch[i], x, y, gridWidth, puzzleId, isSolution, solutionPage, diffLabel, isWorksheet);
            itemsOnCurrentPage++;
        }

        if (itemsOnCurrentPage > 0) {
            drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
            writer.newPage();
        }
        drawEndingPage(&painter, pageWidth, pageHeight);

        painter.end();
        return true;
    }

    bool PdfExporter::exportToPrinter(const std::vector<Core::SudokuGrid>& batch, int basePuzzleCount, QPrinter* printer, bool isA4, const QString& diffLabel, bool isWorksheet) {
        if (batch.empty()) return false;
        QPainter painter(printer);
        if (!painter.isActive()) return false;

        LayoutEngine layout;
        int pageWidth = printer->width();
        int pageHeight = printer->height();

        int frontMatterPages = 3;
        int puzzleStartPage = frontMatterPages + 1;

        drawTitlePage(&painter, pageWidth, pageHeight);
        printer->newPage();

        int currentPage = puzzleStartPage;
        int itemsOnCurrentPage = 0;

        if (isA4) {
            int margin = printer->resolution();
            int topOffset = margin * 1.2;
            int availableWidth = pageWidth - (3 * margin);
            int availableHeight = pageHeight - (3 * margin) - (2 * topOffset) - margin;

            int gridWidth = std::min(availableWidth / 2, availableHeight / 2);
            gridWidth -= (gridWidth % 9);

            int totalPuzzlePages = (basePuzzleCount + 3) / 4;
            int solutionStartPage = (batch.size() > static_cast<size_t>(basePuzzleCount)) ? (puzzleStartPage + totalPuzzlePages) : 0;

            drawTableOfContents(&painter, pageWidth, pageHeight, puzzleStartPage, solutionStartPage);
            printer->newPage();
            drawHowToPlayPage(&painter, pageWidth, pageHeight);
            printer->newPage();

            for (size_t i = 0; i < batch.size(); ++i) {
                bool isSolution = (static_cast<int>(i) >= basePuzzleCount);
                int puzzleId = isSolution ? (i - basePuzzleCount + 1) : (i + 1);

                if (i == static_cast<size_t>(basePuzzleCount) && itemsOnCurrentPage > 0) {
                    drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                    printer->newPage();
                    currentPage++;
                    itemsOnCurrentPage = 0;
                }
                else if (itemsOnCurrentPage == 4) {
                    drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                    printer->newPage();
                    currentPage++;
                    itemsOnCurrentPage = 0;
                }

                int col = itemsOnCurrentPage % 2;
                int row = itemsOnCurrentPage / 2;
                int x = margin + col * (gridWidth + margin);
                int y = margin + topOffset + row * (gridWidth + margin + topOffset);

                int solutionPage = 0;
                if (!isSolution && solutionStartPage > 0) {
                    solutionPage = solutionStartPage + ((puzzleId - 1) / 4);
                }

                layout.drawPuzzle(&painter, batch[i], x, y, gridWidth, puzzleId, isSolution, solutionPage, diffLabel, isWorksheet);
                itemsOnCurrentPage++;
            }
        }
        else {
            int margin = printer->resolution() * 0.7;
            int topOffset = margin * 1.2;
            int availableWidth = pageWidth - (2 * margin);
            int availableHeight = pageHeight - (3 * margin) - (2 * topOffset) - margin;

            int gridWidth = std::min(availableWidth, availableHeight / 2);
            gridWidth -= (gridWidth % 9);
            int xOffset = (pageWidth - gridWidth) / 2;

            int totalPuzzlePages = (basePuzzleCount + 1) / 2;
            int solutionStartPage = (batch.size() > static_cast<size_t>(basePuzzleCount)) ? (puzzleStartPage + totalPuzzlePages) : 0;

            drawTableOfContents(&painter, pageWidth, pageHeight, puzzleStartPage, solutionStartPage);
            printer->newPage();
            drawHowToPlayPage(&painter, pageWidth, pageHeight);
            printer->newPage();

            for (size_t i = 0; i < batch.size(); ++i) {
                bool isSolution = (static_cast<int>(i) >= basePuzzleCount);
                int puzzleId = isSolution ? (i - basePuzzleCount + 1) : (i + 1);

                if (i == static_cast<size_t>(basePuzzleCount) && itemsOnCurrentPage > 0) {
                    drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                    printer->newPage();
                    currentPage++;
                    itemsOnCurrentPage = 0;
                }
                else if (itemsOnCurrentPage == 2) {
                    drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
                    printer->newPage();
                    currentPage++;
                    itemsOnCurrentPage = 0;
                }

                int x = xOffset;
                int y = margin + topOffset + itemsOnCurrentPage * (gridWidth + margin + topOffset);

                int solutionPage = 0;
                if (!isSolution && solutionStartPage > 0) {
                    solutionPage = solutionStartPage + ((puzzleId - 1) / 2);
                }

                layout.drawPuzzle(&painter, batch[i], x, y, gridWidth, puzzleId, isSolution, solutionPage, diffLabel, isWorksheet);
                itemsOnCurrentPage++;
            }
        }

        if (itemsOnCurrentPage > 0) {
            drawPageFooter(&painter, currentPage, pageWidth, pageHeight);
            printer->newPage();
        }
        drawEndingPage(&painter, pageWidth, pageHeight);

        painter.end();
        return true;
    }
}