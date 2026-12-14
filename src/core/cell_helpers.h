#ifndef CELL_HELPERS_H
#define CELL_HELPERS_H

/*
 * File: src/core/cell_helpers.h
 * Owner: Mostafa Al Zarka
 * Layer: Core Engine — Coordinate, Lock & Stats Declarations (NO raylib, NO cin/cout, NO globals)
 *
 * Dependencies Included: None (Base Layer)
 * Dependency Functions Called: None
 *
 * Functions to Declare Here:
 *   1. isValidCoordAndValue(row, col, val by value) -> bool
 *   2. isCellEditable(const isGiven[9][9], row, col by value) -> bool
 *   3. resetGameStats(moveCount, hintCount, stepCount by ref) -> void
 */

// Purpose:    Check that a cell position and a digit are valid.
// Parameters: row, col (by value) - array indices, valid range 0..8
//             val      (by value) - Sudoku digit, valid range 1..9
// Returns:    true if row, col and val are all in range, false otherwise.
bool isValidCoordAndValue(int row, int col, int val);

// Purpose:    Check whether the player is allowed to change cell (row, col).
// Parameters: isGiven  (const 9x9 array) - true marks a fixed starting clue
//             row, col (by value)        - array indices, valid range 0..8
// Returns:    true only if (row, col) is inside the board AND is not a given clue.
bool isCellEditable(const bool isGiven[9][9], int row, int col);

// Purpose:    Reset the game counters to 0 when a New Game starts.
// Parameters: moveCount, hintCount, stepCount (by reference) - the caller's
//             own variables are changed, so main() sees the zeros.
// Returns:    nothing.
void resetGameStats(int &moveCount, int &hintCount, int &stepCount);

#endif