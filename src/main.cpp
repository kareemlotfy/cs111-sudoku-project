// Phase 1 (Console MVP) includes:
#include "core/board_utils.h"
#include "core/cell_helpers.h"
#include "core/rules_and_hints.h"
#include "core/win_and_input.h"
#include "core/generator_solver.h"

// Phase 2 (raylib GUI) includes:
#include "raylib.h"
#include "ui/ui_theme.h"
#include "ui/ui_app_solver.h"
#include "ui/ui_layout.h"
#include "ui/ui_board_cells.h"
#include "ui/ui_controls.h"
#include "ui/ui_header_modals.h"

/*
 * File: src/main.cpp
 * Owner: Omar Mohamed (with Ahmed Ismail for integration & review)
 * Layer: Application Entry Point (Phase 1: Console MVP -> Phase 2: raylib Game Loop)
 *
 * Local State Owned Inside main() (ZERO global variables!):
 *   - board[9][9], solution[9][9], isGiven[9][9]
 *   - playerName, emptyTarget, moveCount, hintCount, stepCount
 *   - selectedRow, selectedCol, errorRow, errorCol, hintRow, hintCol
 *   - screenState, feedbackMsg, solverLog, timers
 *
 * Dependency Functions Called Inside main() (in order):
 *   1. Startup:
 *      - initAppWindow(...)            [ui_app_solver.h - Ahmed]
 *      - initializeBoard(...)          [core/board_utils.h - Abdrahman]
 *      - resetGameStats(...)           [core/cell_helpers.h - Mostafa]
 *   2. Per-Frame Input & Update:
 *      - handleStartScreenInput(...)   [ui_controls.h - Omar]
 *      - handleGameInput(...)          [ui_controls.h - Omar]
 *   3. Per-Frame Draw (BeginDrawing -> EndDrawing):
 *      - drawStartScreen(...)          [ui_layout.h - Mostafa]
 *      - drawTextInputBox(...)         [ui_controls.h - Omar]
 *      - drawTopHeaderBar(...)         [ui_header_modals.h - Abdrahman] (uses countEmptyCells)
 *      - drawBoardHighlightsAndCells(...) [ui_board_cells.h - Kareem]
 *      - drawBoardGridAndLabels(...)   [ui_layout.h - Mostafa]
 *      - drawNumberPadAndActions(...)  [ui_controls.h - Omar]
 *      - drawFeedbackToast(...)        [ui_board_cells.h - Kareem]
 *      - drawSolverLogPanel(...)       [ui_app_solver.h - Ahmed]
 *      - drawVictoryAndExitModals(...) [ui_header_modals.h - Abdrahman]
 *   4. Shutdown:
 *      - shutdownAppWindow(...)        [ui_app_solver.h - Ahmed]
 */