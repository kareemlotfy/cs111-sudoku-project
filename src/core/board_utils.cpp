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
#include "generator_solver.h"
#include <cstring>

void initializeBoard(int board[SIZE][SIZE], bool isGiven[SIZE][SIZE]) {
    memset(board, 0, sizeof(int) * SIZE * SIZE);
    memset(isGiven, false, sizeof(bool) * SIZE * SIZE);

    generateCompleteBoard(board);
}

int getBoxIndex(int row, int col) {
    return (row / 3) * 3 + (col / 3);
}