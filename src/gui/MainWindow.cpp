#include "gui/MainWindow.h"
#include "ui_MainWindow.h"
#include "gui/GridWidget.h"
#include "core/SudokuSolver.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QPrinter>
#include <QPrintDialog>

MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent),
    ui(std::make_unique<Ui::MainWindow>()),
    m_gridWidget(new GridWidget(this))
{
    ui->setupUi(this);

    QLayoutItem* oldPlaceholder = ui->previewLayout->takeAt(0);
    if (oldPlaceholder && oldPlaceholder->widget()) {
        delete oldPlaceholder->widget();
        delete oldPlaceholder;
    }
    ui->previewLayout->addWidget(m_gridWidget);

    connect(ui->btnGeneratePreview, &QPushButton::clicked, this, &MainWindow::onGenerateClicked);
    connect(ui->btnExportPdf, &QPushButton::clicked, this, &MainWindow::onExportPdfClicked);
    connect(ui->btnPrint, &QPushButton::clicked, this, &MainWindow::onDirectPrintClicked);
}

MainWindow::~MainWindow() {}

void MainWindow::onGenerateClicked() {
    Core::Difficulty targetDiff = Core::Difficulty::Easy;

    QString diffText = ui->comboDifficulty->currentText();
    if (diffText == "Medium") targetDiff = Core::Difficulty::Medium;
    else if (diffText == "Hard") targetDiff = Core::Difficulty::Hard;
    else if (diffText == "Expert") targetDiff = Core::Difficulty::Expert;

    Core::SudokuGrid generatedGrid = m_generator.generatePuzzle(targetDiff);
    m_gridWidget->setGrid(generatedGrid);
}

void MainWindow::onExportPdfClicked() {
    QString filePath = QFileDialog::getSaveFileName(this, "Export PDF", "", "PDF Documents (*.pdf)");
    if (filePath.isEmpty()) return;

    Core::Difficulty targetDiff = Core::Difficulty::Easy;
    QString diffText = ui->comboDifficulty->currentText();
    QString diffLocalized = "Ușor";

    if (diffText == "Medium") { targetDiff = Core::Difficulty::Medium; diffLocalized = "Mediu"; }
    else if (diffText == "Hard") { targetDiff = Core::Difficulty::Hard; diffLocalized = "Dificil"; }
    else if (diffText == "Expert") { targetDiff = Core::Difficulty::Expert; diffLocalized = "Expert"; }

    int puzzleCount = ui->spinCount->value();
    bool includeSolutions = ui->checkSolutions->isChecked();
    bool isWorksheet = ui->checkWorksheet->isChecked();

    std::vector<Core::SudokuGrid> batchPuzzles;
    std::vector<Core::SudokuGrid> batchSolutions;

    batchPuzzles.reserve(puzzleCount);
    if (includeSolutions) {
        batchSolutions.reserve(puzzleCount);
    }

    ui->btnExportPdf->setEnabled(false);
    ui->btnExportPdf->setText("Generating...");
    QApplication::processEvents();

    Core::SudokuSolver solver;

    for (int i = 0; i < puzzleCount; ++i) {
        Core::SudokuGrid puzzle = m_generator.generatePuzzle(targetDiff);
        batchPuzzles.push_back(puzzle);

        if (includeSolutions) {
            Core::SudokuGrid solution = puzzle;
            solver.solve(solution);
            batchSolutions.push_back(solution);
        }
    }

    if (includeSolutions) {
        batchPuzzles.insert(batchPuzzles.end(), batchSolutions.begin(), batchSolutions.end());
    }

    bool success = false;
    if (ui->comboLayout->currentText().contains("A4")) {
        success = m_exporter.exportToA4(batchPuzzles, puzzleCount, filePath, diffLocalized, isWorksheet);
    }
    else {
        success = m_exporter.exportToA5(batchPuzzles, puzzleCount, filePath, diffLocalized, isWorksheet);
    }

    ui->btnExportPdf->setEnabled(true);
    ui->btnExportPdf->setText("Publish to PDF");

    if (success) {
        QMessageBox::information(this, "Success", "Puzzle book exported successfully!");
    }
    else {
        QMessageBox::critical(this, "Error", "Failed to write PDF file. Ensure the file is not currently open in another program.");
    }
}

void MainWindow::onDirectPrintClicked() {
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dialog(&printer, this);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Core::Difficulty targetDiff = Core::Difficulty::Easy;
    QString diffText = ui->comboDifficulty->currentText();
    QString diffLocalized = "Ușor";

    if (diffText == "Medium") { targetDiff = Core::Difficulty::Medium; diffLocalized = "Mediu"; }
    else if (diffText == "Hard") { targetDiff = Core::Difficulty::Hard; diffLocalized = "Dificil"; }
    else if (diffText == "Expert") { targetDiff = Core::Difficulty::Expert; diffLocalized = "Expert"; }

    int puzzleCount = ui->spinCount->value();
    bool includeSolutions = ui->checkSolutions->isChecked();
    bool isWorksheet = ui->checkWorksheet->isChecked();

    std::vector<Core::SudokuGrid> batchPuzzles;
    std::vector<Core::SudokuGrid> batchSolutions;

    batchPuzzles.reserve(puzzleCount);
    if (includeSolutions) {
        batchSolutions.reserve(puzzleCount);
    }

    ui->btnPrint->setEnabled(false);
    ui->btnPrint->setText("Spooling...");
    QApplication::processEvents();

    Core::SudokuSolver solver;

    for (int i = 0; i < puzzleCount; ++i) {
        Core::SudokuGrid puzzle = m_generator.generatePuzzle(targetDiff);
        batchPuzzles.push_back(puzzle);

        if (includeSolutions) {
            Core::SudokuGrid solution = puzzle;
            solver.solve(solution);
            batchSolutions.push_back(solution);
        }
    }

    if (includeSolutions) {
        batchPuzzles.insert(batchPuzzles.end(), batchSolutions.begin(), batchSolutions.end());
    }

    bool isA4 = ui->comboLayout->currentText().contains("A4");
    bool success = m_exporter.exportToPrinter(batchPuzzles, puzzleCount, &printer, isA4, diffLocalized, isWorksheet);

    ui->btnPrint->setEnabled(true);
    ui->btnPrint->setText("Direct Print");

    if (success) {
        QMessageBox::information(this, "Success", "Puzzle book sent to the printer successfully!");
    }
    else {
        QMessageBox::critical(this, "Error", "Failed to communicate with the print service.");
    }
}