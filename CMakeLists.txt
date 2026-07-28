# CMakeList.txt : CMake project for SudokuPress
cmake_minimum_required(VERSION 3.16)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("SudokuPress" LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets PrintSupport)

# ==========================================
# 1. SOURCE GROUPING
# ==========================================

set(CORE_SOURCES
    "src/core/SudokuGenerator.h"
    "src/core/SudokuGenerator.cpp"
    "src/core/SudokuSolver.h"
    "src/core/SudokuSolver.cpp"
    "src/core/DifficultyEstimator.h"
    "src/core/DifficultyEstimator.cpp"
    "src/core/Types.h"
)

set(GUI_SOURCES
    "src/gui/MainWindow.h"
    "src/gui/MainWindow.cpp"
    "src/gui/GridWidget.h"
    "src/gui/GridWidget.cpp"
)

set(EXPORT_SOURCES
    "src/export/PdfExporter.h"
    "src/export/PdfExporter.cpp"
    "src/export/LayoutEngine.h"
    "src/export/LayoutEngine.cpp"
)

set(RESOURCE_SOURCES "resources/SudokuPress.qrc")
set(MAIN_SOURCE "src/main.cpp")

# ==========================================
# 2. MAIN DESKTOP APPLICATION TARGET
# ==========================================

add_executable(SudokuPress  WIN32
    ${MAIN_SOURCE} 
    ${CORE_SOURCES} 
    ${GUI_SOURCES} 
    ${EXPORT_SOURCES}
    ${RESOURCE_SOURCES}
)

target_include_directories(SudokuPress PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(SudokuPress PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::PrintSupport)

# ==========================================
# 3. TEST CONSOLE APPLICATION TARGET
# ==========================================

set(TEST_SOURCES
    "tests/test_solver.cpp"
    "tests/test_generator.cpp"
    "tests/test_estimator.cpp"
)

add_executable(SudokuPress_Tests ${TEST_SOURCES} ${CORE_SOURCES})
target_include_directories(SudokuPress_Tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# ==========================================
# 4. COMPILER STANDARDS
# ==========================================

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET SudokuPress PROPERTY CXX_STANDARD 20)
  set_property(TARGET SudokuPress PROPERTY CXX_STANDARD_REQUIRED ON)
  set_property(TARGET SudokuPress_Tests PROPERTY CXX_STANDARD 20)
  set_property(TARGET SudokuPress_Tests PROPERTY CXX_STANDARD_REQUIRED ON)
endif()