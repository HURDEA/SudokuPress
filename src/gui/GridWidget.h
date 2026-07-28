#pragma once
#include <QWidget>
#include "core/Types.h"

/**
 * @class GridWidget
 * @brief A custom QWidget responsible for rendering a 9x9 Sudoku grid visually.
 */
class GridWidget : public QWidget {
    Q_OBJECT

public:
    explicit GridWidget(QWidget* parent = nullptr);

    /**
     * @brief Updates the internal grid data and queues a repaint event.
     *
     * Complexity Analysis:
     * - Best Case: \Omega(N^2) where N is the grid dimension (9) to copy the array.
     * - Worst Case: O(N^2) array deep copy.
     * - Average Case: \Theta(N^2) standard array assignment overhead.
     *
     * @param newGrid The new grid layout to be rendered.
     */
    void setGrid(const Core::SudokuGrid& newGrid);

protected:
    /**
     * @brief Core drawing routine overridden from QWidget.
     *
     * Complexity Analysis:
     * - Best Case: \Omega(N^2) to iterate and paint all 81 cells.
     * - Worst Case: O(N^2) executing QPainter commands for the full grid.
     * - Average Case: \Theta(N^2) continuous linear operations per repaint.
     *
     * @param event The triggered Qt paint event parameters.
     */
    void paintEvent(QPaintEvent* event) override;

private:
    Core::SudokuGrid m_grid;
};