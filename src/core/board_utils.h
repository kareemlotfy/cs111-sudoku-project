#ifndef BOARD_UTILS_H
#define BOARD_UTILS_H
/*
- File: src/core/board_utils.h
- Owner: Abdrahman Abukhalil
- Layer: Core Engine — Base Utility Declarations (NO raylib, NO cin/cout, NO globals)
 *
- Dependencies Included: None (Base Layer)
- Dependency Functions Called: None
 *
- Functions to Declare Here:
-   1. initializeBoard(board[9][9], isGiven[9][9]) -> void
-   2. copyBoard(const src[9][9], dest[9][9]) -> void
-   3. countEmptyCells(const board[9][9]) -> int
-   4. isEmptyCountInRange(count by value) -> bool  // checks 40..64
 */
constexpr int SIZE = 9;
// Allowed range for the number of empty cells requested by the player (inclusive).
constexpr int MIN_EMPTY_CELLS = 40;
constexpr int MAX_EMPTY_CELLS = 64;
// Stores the top-left starting coordinates {row, col} for each of the nine 3x3 boxes.
// To traverse a specific box, start at its {row, col} and move 3 steps right and 3 steps down.
constexpr int BOX[9][2] = {
    {0, 0}, {0, 3}, {0, 6}, // Top row of boxes (0, 1, 2)
    {3, 0}, {3, 3}, {3, 6}, // Middle row of boxes (3, 4, 5)
    {6, 0}, {6, 3}, {6, 6}  // Bottom row of boxes (6, 7, 8)
};
// Resets every cell in `board` to 0 and marks every cell in `isGiven` as false.
void initializeBoard(int board[SIZE][SIZE], bool isGiven[SIZE][SIZE]);
// Copies all 81 values from `src` into `dest` (src is read-only).
void copyBoard(const int src[SIZE][SIZE], int dest[SIZE][SIZE]);
// Returns how many cells in `board` are currently empty (equal to 0).
int countEmptyCells(const int board[SIZE][SIZE]);
// Returns true if `count` is within [MIN_EMPTY_CELLS, MAX_EMPTY_CELLS] = [40, 64].
bool isEmptyCountInRange(int count);
// Helper to map any (row, col) cell to its 3x3 box index (0 to 8).
int getBoxIndex(int row, int col);
#endif