/*
 * File: src/ui/ui_controls.h
 * Owner: Omar Mohamed (Intermediate)
 * Layer: Phase 2 raylib UI — Interactive Input Boxes, Number Pad & Event Controller
 *
 * Dependencies:
 *   - raylib.h
 *   - <string>, <vector>
 *   - ui_theme.h                  (Mostafa + Ahmed)
 *   - ui_layout.h                 (Mostafa — reuses drawRoundedButton)
 *   - core/board_utils.h          (Abdrahman)
 *   - core/cell_helpers.h         (Mostafa)
 *   - core/rules_and_hints.h      (Kareem)
 *   - core/win_and_input.h        (Omar)
 *   - core/generator_solver.h     (Ahmed)
 *
 * Used By:
 *   - src/main.cpp (Omar)
 *
 * Functions to Declare Here:
 *   1. drawTextInputBox(bounds, text, placeholder, isFocused, font by value) -> void
 *   2. drawNumberPadAndActions(panelOrigin, mousePos, font by value) -> void
 *   3. handleStartScreenInput(playerName, customText, emptyTarget, screenState, errMsg by ref) -> bool
 *   4. handleGameInput(board, solution, isGiven, selectedRow, selectedCol, moveCount, hintCount, feedbackMsg, solverLog, screenState by ref) -> void
 */
