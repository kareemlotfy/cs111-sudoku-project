/*
- File: src/core/board_utils.cpp
- Owner: Abdrahman Abukhalil
- Layer: Core Engine — Base Utility Implementations (NO raylib, NO cin/cout)
 *
- Dependencies Included:
-   - "board_utils.h"
 *
- Dependency Functions Called:
-   - None (Base Layer)
 *
- Functions to Implement Here:
-   - initializeBoard, copyBoard, countEmptyCells, isEmptyCountInRange
 */

#include "board_utils.h"
#include <cstring>

// Resets every cell of the board to 0 (empty) and every isGiven flag to false.
void initializeBoard(int board[SIZE][SIZE], bool isGiven[SIZE][SIZE]) {
    memset(board, 0, sizeof(int) * SIZE * SIZE);
    memset(isGiven, false, sizeof(bool) * SIZE * SIZE);
}

// Copies all 81 values from src into dest, cell by cell.
void copyBoard(const int src[SIZE][SIZE], int dest[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            dest[r][c] = src[r][c];
        }
    }
}

// Visits all 81 cells and counts the ones equal to 0 (empty).
int countEmptyCells(const int board[SIZE][SIZE]) {
    int count = 0;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == 0) {
                count++;
            }
        }
    }
    return count;
}

// Checks that the requested empty-cell count is inside the allowed range [40, 64].
bool isEmptyCountInRange(int count) {
    return count >= MIN_EMPTY_CELLS && count <= MAX_EMPTY_CELLS;
}

int getBoxIndex(int row, int col) {
    return (row / 3) * 3 + (col / 3);
}