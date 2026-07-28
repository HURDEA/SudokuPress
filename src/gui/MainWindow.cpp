#include "gui/MainWindow.h"
#include "ui_MainWindow.h"
#include "gui/GridWidget.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QPrinter>
#include <QPrintDialog>
#include "core/SudokuSolver.h"

/**
 * @brief Constructs the MainWindow and initializes the UI components.
 *
 * Complexity Analysis:
 * - Best Case (BC): Omega(1) layout execution.
 * - Worst Case (WC): O(1) widget instantiation and UI setup.
 * - Average Case (AC): Theta(1) constant overhead layout execution.
 *
 * @param parent Optional parent widget pointer.
 */
MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent),
    ui(std::make_unique<Ui::MainWindow>()),
    m_gridWidget(new GridWidget(this))
{
    ui->setupUi(this);

    // Remove the placeholder label and inject our custom expanding GridWidget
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

/**
 * @brief Destroys the MainWindow object and cleans up UI resources.
 *
 * Complexity Analysis:
 * - Best Case (BC): Omega(1) for smart pointer cleanup.
 * - Worst Case (WC): O(1) deterministic destruction.
 * - Average Case (AC): Theta(1) constant time destruction.
 */
MainWindow::~MainWindow() {}

/**
 * @brief Handles the 'Generate Preview' button click event.
 *
 * Complexity Analysis:
 * - Best Case (BC): Omega(1) setup time before handing execution to generator.
 * - Worst Case (WC): O(9^81) bounded entirely by the Generator's backtracking worst case.
 * - Average Case (AC): Theta(C * 9^B) mirroring the generator's underlying asymptotic complexity.
 */
void MainWindow::onGenerateClicked() {
    Core::Difficulty targetDiff = Core::Difficulty::Easy;

    QString diffText = ui->comboDifficulty->currentText();
    if (diffText == "Medium") targetDiff = Core::Difficulty::Medium;
    else if (diffText == "Hard") targetDiff = Core::Difficulty::Hard;
    else if (diffText == "Expert") targetDiff = Core::Difficulty::Expert;

    Core::SudokuGrid generatedGrid = m_generator.generatePuzzle(targetDiff);

    m_gridWidget->setGrid(generatedGrid);
}

/**
 * @brief Handles the PDF export sequence, invoking file dialogs and batch generation.
 *
 * Complexity Analysis:
 * - Best Case (BC): \Omega(1) if the user cancels the file dialog.
 * - Worst Case (WC): O(P \cdot 9^{81}) where P is the requested puzzle count (doubled if solutions are enabled) and the generator hits peak backtracking limits.
 * - Average Case (AC): \Theta(P \cdot (C \cdot 9^B) + P \cdot N^2) composite cost of batch generation, solving, and PDF rendering.
 */
void MainWindow::onExportPdfClicked() {
    QString filePath = QFileDialog::getSaveFileName(this, "Export PDF", "", "PDF Documents (*.pdf)");
    if (filePath.isEmpty()) return;

    Core::Difficulty targetDiff = Core::Difficulty::Easy;
    QString diffText = ui->comboDifficulty->currentText();
    if (diffText == "Medium") targetDiff = Core::Difficulty::Medium;
    else if (diffText == "Hard") targetDiff = Core::Difficulty::Hard;
    else if (diffText == "Expert") targetDiff = Core::Difficulty::Expert;

    int puzzleCount = ui->spinCount->value();
    bool includeSolutions = ui->checkSolutions->isChecked();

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
        // Generate the base puzzle
        Core::SudokuGrid puzzle = m_generator.generatePuzzle(targetDiff);
        batchPuzzles.push_back(puzzle);

        // If requested, solve a copy of it and store it for the booklet end
        if (includeSolutions) {
            Core::SudokuGrid solution = puzzle;
            solver.solve(solution);
            batchSolutions.push_back(solution);
        }
    }

    // Concatenate the solutions to the end of the puzzle batch
    if (includeSolutions) {
        batchPuzzles.insert(batchPuzzles.end(), batchSolutions.begin(), batchSolutions.end());
    }

    bool success = false;
    if (ui->comboLayout->currentText().contains("A4")) {
        success = m_exporter.exportToA4(batchPuzzles, puzzleCount, filePath);
    }
    else {
        success = m_exporter.exportToA5(batchPuzzles, puzzleCount, filePath);
    }

    ui->btnExportPdf->setEnabled(true);
    ui->btnExportPdf->setText("Export to PDF");

    if (success) {
        QMessageBox::information(this, "Success", "Puzzle book exported successfully!");
    }
    else {
        QMessageBox::critical(this, "Error", "Failed to write PDF file. Ensure the file is not currently open in another program.");
    }
}

/**
 * @brief Initiates hardware print spooling through the native OS dialogue.
 *
 * Complexity Analysis:
 * - Best Case (BC): \Omega(1) if the user aborts the print dialog.
 * - Worst Case (WC): O(P \cdot 9^{81}) bounded by generator complexity limit on P puzzles.
 * - Average Case (AC): \Theta(P \cdot (C \cdot 9^B)) batch generation and solving logic combined with spooling time.
 */
void MainWindow::onDirectPrintClicked() {
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog dialog(&printer, this);

    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    Core::Difficulty targetDiff = Core::Difficulty::Easy;
    QString diffText = ui->comboDifficulty->currentText();
    if (diffText == "Medium") targetDiff = Core::Difficulty::Medium;
    else if (diffText == "Hard") targetDiff = Core::Difficulty::Hard;
    else if (diffText == "Expert") targetDiff = Core::Difficulty::Expert;

    int puzzleCount = ui->spinCount->value();
    bool includeSolutions = ui->checkSolutions->isChecked();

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
    bool success = m_exporter.exportToPrinter(batchPuzzles, puzzleCount, &printer, isA4);

    ui->btnPrint->setEnabled(true);
    ui->btnPrint->setText("Direct Print");

    if (success) {
        QMessageBox::information(this, "Success", "Puzzle book sent to the printer successfully!");
    }
    else {
        QMessageBox::critical(this, "Error", "Failed to communicate with the print service.");
    }
}