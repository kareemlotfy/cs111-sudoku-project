/*
 * File: src/main.cpp
 * Owner: Omar Mohamed (with Ahmed Ismail for integration & review)
 * Layer: Application Entry Point (Phase 1: Console MVP -> Phase 2: raylib Game Loop)
 *
 * Dependencies (Phase 1 - Console MVP):
 *   - core/board_utils.h       (Abdrahman)
 *   - core/cell_helpers.h      (Mostafa)
 *   - core/rules_and_hints.h   (Kareem)
 *   - core/win_and_input.h     (Omar)
 *   - core/generator_solver.h  (Ahmed)
 *
 * Additional Dependencies (Phase 2 - raylib GUI):
 *   - raylib.h
 *   - ui/ui_theme.h            (Mostafa + Ahmed)
 *   - ui/ui_app_solver.h       (Ahmed)
 *   - ui/ui_layout.h           (Mostafa)
 *   - ui/ui_board_cells.h      (Kareem)
 *   - ui/ui_controls.h         (Omar)
 *   - ui/ui_header_modals.h    (Abdrahman)
 *
 * Local State Owned Inside main() (ZERO global variables!):
 *   - board[9][9], solution[9][9], isGiven[9][9]
 *   - playerName, emptyTarget, moveCount, hintCount, stepCount
 *   - selectedRow, selectedCol, errorRow, errorCol, hintRow, hintCol
 *   - screenState, feedbackMsg, solverLog, timers
 *
 * Responsibilities:
 *   - Initialize window/font (Phase 2) and clean local state
 *   - Run main loop: Input/Update -> BeginDrawing -> Draw Layers -> EndDrawing
 *   - Unload font and close window cleanly on exit
 */
