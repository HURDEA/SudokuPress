#include <QApplication>
#include "gui/MainWindow.h"

/**
 * @brief System entry point for the primary application executable.
 *
 * Complexity Analysis:
 * - Best Case: \Omega(1) core setup and memory allocation.
 * - Worst Case: O(1) initialization sequence.
 * - Average Case: \Theta(1) constant overhead before entering the Qt event loop.
 *
 * @param argc Application argument count.
 * @param argv Application argument vector.
 * @return int Exit status code.
 */
int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.show();

    return app.exec();
}