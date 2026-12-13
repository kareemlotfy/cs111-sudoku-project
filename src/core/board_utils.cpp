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

void initializeBoard(int board[SIZE][SIZE], bool isGiven[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = 0;
            isGiven[r][c] = false;
        }
    }
}

int getBoxIndex(int row, int col) {
    return (row / 3) * 3 + (col / 3);
}