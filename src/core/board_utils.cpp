#include "board_utils.h"

/*
 * File: src/core/board_utils.cpp
 * Owner: Abdrahman Abukhalil
 * Layer: Core Engine — Base Utility Implementations (NO raylib, NO cin/cout)
 *
 * Dependencies Included:
 *   - "board_utils.h"
 *
 * Dependency Functions Called:
 *   - None (Base Layer)
 *
 * Functions to Implement Here:
 *   - initializeBoard, copyBoard, countEmptyCells, isEmptyCountInRange
 */

#include "board_utils.h"
#include <cstring>

void loadSampleBoard(int grid[SIZE][SIZE]) {
    // A complete, valid Sudoku board ready for testing
    const int sample[SIZE][SIZE] = {
        {5, 3, 4, 6, 7, 8, 9, 1, 2},
        {6, 7, 2, 1, 9, 5, 3, 4, 8},
        {1, 9, 8, 3, 4, 2, 5, 6, 7},
        {8, 5, 9, 7, 6, 1, 4, 2, 3},
        {4, 2, 6, 8, 5, 3, 7, 9, 1},
        {7, 1, 3, 9, 2, 4, 8, 5, 6},
        {9, 6, 1, 5, 3, 7, 2, 8, 4},
        {2, 8, 7, 4, 1, 9, 6, 3, 5},
        {3, 4, 5, 2, 8, 6, 1, 7, 9}
    };

    std::memcpy(grid, sample, sizeof(sample));
}

int getBoxIndex(int row, int col) {
    return (row / 3) * 3 + (col / 3);
}