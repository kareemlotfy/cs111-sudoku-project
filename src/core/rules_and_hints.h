#ifndef RULES_AND_HINTS_H
#define RULES_AND_HINTS_H

#include <string>

/*
 * File: src/core/rules_and_hints.h
 * Owner: Kareem Mohammed
 * Layer: Core Engine — Rules, Moves, Erase & Hint Declarations (NO raylib, NO cin/cout, NO globals)
 *
 * Dependencies Included:
 *   - <string>
 *
 * Functions to Declare Here:
 *   1. isValidPlacement(const board[9][9], row, col, val by value, conflictMsg by ref) -> bool
 *   2. applyPlayerMove(board[9][9], const isGiven[9][9], row, col, val by value, moveCount by ref, feedbackMsg by ref) -> bool
 *   3. erasePlayerCell(board[9][9], const isGiven[9][9], row, col by value, feedbackMsg by ref) -> bool
 *   4. provideHint(board[9][9], const solution[9][9], const isGiven[9][9], hintCount, outRow, outCol, outVal, hintMsg by ref) -> bool
 */

bool isValidPlacement(const int board[9][9], int row, int col, int val, std::string &conflictMsg);
bool applyPlayerMove(int board[9][9], const bool isGiven[9][9], int row, int col, int val, int &moveCount, std::string &feedbackMsg);
bool erasePlayerCell(int board[9][9], const bool isGiven[9][9], int row, int col, std::string &feedbackMsg);
bool provideHint(int board[9][9], const int solution[9][9], const bool isGiven[9][9], int &hintCount, int &outRow, int &outCol, int &outVal, std::string &hintMsg);

#endif