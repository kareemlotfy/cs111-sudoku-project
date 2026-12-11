#ifndef BOARD_UTILS_H
#define BOARD_UTILS_H

/*
 * File: src/core/board_utils.h
 * Owner: Abdrahman Abukhalil
 * Layer: Core Engine — Base Utility Declarations (NO raylib, NO cin/cout, NO globals)
 *
 * Dependencies Included: None (Base Layer)
 * Dependency Functions Called: None
 *
 * Functions to Declare Here:
 *   1. initializeBoard(board[9][9], isGiven[9][9]) -> void
 *   2. copyBoard(const src[9][9], dest[9][9]) -> void
 *   3. countEmptyCells(const board[9][9]) -> int
 *   4. isEmptyCountInRange(count by value) -> bool  // checks 40..81
 */

constexpr int SIZE = 9;

// Stores the top-left starting coordinates {row, col} for each of the nine 3x3 boxes.
// To traverse a specific box, start at its {row, col} and move 3 steps right and 3 steps down.
constexpr int BOX[9][2] = {
    {0, 0}, {0, 3}, {0, 6}, // Top row of boxes (0, 1, 2)
    {3, 0}, {3, 3}, {3, 6}, // Middle row of boxes (3, 4, 5)
    {6, 0}, {6, 3}, {6, 6}  // Bottom row of boxes (6, 7, 8)
};

// Copies a complete, valid sample Sudoku board into `grid` for testing.
// You can zero out specific cells (set to 0) to test solver or digging algorithms.
void loadSampleBoard(int grid[SIZE][SIZE]);

// Helper to map any (row, col) cell to its 3x3 box index (0 to 8)
int getBoxIndex(int row, int col);

#endif