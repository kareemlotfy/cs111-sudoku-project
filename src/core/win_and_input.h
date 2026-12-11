/*
 * File: src/core/win_and_input.h
 * Owner: Omar Mohamed (Intermediate)
 * Layer: Core Engine — Win Check & Input Validation Declarations (NO raylib, NO cin/cout, NO globals)
 *
 * Dependencies:
 *   - <string>
 *   - board_utils.h     (Abdrahman — countEmptyCells)
 *   - rules_and_hints.h (Kareem — isValidPlacement)
 *
 * Used By:
 *   - src/ui/ui_controls.cpp (Omar)
 *   - src/main.cpp           (Omar)
 *
 * Functions to Declare Here:
 *   1. isBoardCompleteAndValid(const board[9][9]) -> bool
 *   2. validatePlayerName(rawName by value, cleanName by ref, errMsg by ref) -> bool
 *   3. parseAndValidateInt(rawText, minVal, maxVal by value, outNum by ref, errMsg by ref) -> bool
 */
