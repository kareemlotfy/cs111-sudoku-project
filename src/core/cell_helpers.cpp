#include "cell_helpers.h"

/*
 * File: src/core/cell_helpers.cpp
 * Owner: Mostafa Al Zarka
 * Layer: Core Engine — Coordinate, Lock & Stats Implementations (NO raylib, NO cin/cout)
 *
 * Dependencies Included:
 *   - "cell_helpers.h"
 *
 * Dependency Functions Called:
 *   - None (Base Layer)
 *
 * Functions to Implement Here:
 *   - isValidCoordAndValue, isCellEditable, resetGameStats
 */

bool isValidCoordAndValue(int row, int col, int val) {
    // All three conditions must be true (&&): row and col are array
    // indices 0..8, val is a Sudoku digit 1..9.
    if (row<=-1 || row>=9){
        return false;
    }
    if (col<=-1 || col>=9)
    {
        return false;
    }
    if (val <=0 || val>=10)
    {
        return false;
    
}
 else{return true;
}
}
bool isCellEditable(const bool isGiven[9][9], int row, int col) {
    // Check the bounds FIRST: reading isGiven[9][0] or isGiven[-1][3] would
    // read memory outside the array and could crash the game.
    // Inside the board: editable only if it is NOT a given clue.
    if (row<=-1 || row>=9){
        return false;
    }
    if (col<=-1 || col>=9)
    {
        return false;
    }
    if (isGiven[row][col] == true){
        return false;
    }
    else {
        return true;
    }
}

void resetGameStats(int &moveCount, int &hintCount, int &stepCount) {
    moveCount = 0;
    hintCount = 0;
    stepCount = 0;
}