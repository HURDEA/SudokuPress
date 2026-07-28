#pragma once
#include <QMainWindow>
#include <memory>
#include "core/SudokuGenerator.h"
#include "export/PdfExporter.h"

namespace Ui {
    class MainWindow;
}

class GridWidget;

/**
 * @class MainWindow
 * @brief The primary controller and window for the SudokuPress GUI.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onGenerateClicked();
    void onExportPdfClicked();

    /**
     * @brief Initiates hardware print spooling through the native OS dialogue.
     *
     * Complexity Analysis:
     * - Best Case: \Omega(1) user aborts dialog.
     * - Worst Case: O(P \cdot 9^{81}) bounded by generator complexity limit on P puzzles.
     * - Average Case: \Theta(P \cdot (C \cdot 9^B)) batch generation logic.
     */
    void onDirectPrintClicked();

private:
    std::unique_ptr<Ui::MainWindow> ui;
    GridWidget* m_gridWidget;
    Core::SudokuGenerator m_generator;
    Export::PdfExporter m_exporter;
};