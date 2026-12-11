/*
 * File: src/core/rules_and_hints.h
 * Owner: Kareem Mohammed (Intermediate)
 * Layer: Core Engine — Rules, Moves, Erase & Hint Declarations (NO raylib, NO cin/cout, NO globals)
 *
 * Dependencies:
 *   - <string>
 *   - cell_helpers.h (Mostafa — for isValidCoordAndValue & isCellEditable)
 *
 * Used By:
 *   - src/core/win_and_input.cpp    (Omar — reuses isValidPlacement)
 *   - src/core/generator_solver.cpp (Ahmed — reuses isValidPlacement)
 *   - src/ui/ui_controls.cpp        (Omar — calls applyPlayerMove, erasePlayerCell, provideHint)
 *   - src/main.cpp                  (Omar)
 *
 * Functions to Declare Here:
 *   1. isValidPlacement(const board[9][9], row, col, val by value, conflictMsg by ref) -> bool
 *   2. applyPlayerMove(board[9][9], const isGiven[9][9], row, col, val by value, moveCount by ref, feedbackMsg by ref) -> bool
 *   3. erasePlayerCell(board[9][9], const isGiven[9][9], row, col by value, feedbackMsg by ref) -> bool
 *   4. provideHint(board[9][9], const solution[9][9], const isGiven[9][9], hintCount, outRow, outCol, outVal, hintMsg by ref) -> bool
 */
