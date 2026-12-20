#ifndef GENERATOR_SOLVER_H
#define GENERATOR_SOLVER_H
#include "board_utils.h"
#include <string>

/*
 * File: src/core/generator_solver.h
 * Owner: Ahmed Ismail
 * Layer: Core Engine — Random Generator, Carver & Step-by-Step Logical Solver (NO raylib, NO cin/cout, NO globals)
 *
 * Dependencies Included:
 *   - <string>
 *
 * Functions to Declare Here:
 *   1. generateCompleteBoard(solution[9][9]) -> bool
 *   2. createPuzzle(const solution[9][9], board[9][9], isGiven[9][9], emptyTarget by value) -> void
 *   3. findNextLogicalStep(const board[9][9], outRow, outCol, outVal, outReason by ref) -> bool
 *   4. applyLogicalStep(board[9][9], stepNum, outLogEntry, outRow, outCol by ref) -> bool
*/

void generateCompleteBoard(int solution[SIZE][SIZE]);
void createPuzzle(int solution[SIZE][SIZE], int board[SIZE][SIZE], bool isGiven[SIZE][SIZE], int emptyTarget);
bool findNextLogicalStep(int board[SIZE][SIZE], int& outRow, int& outCol, int& outVal, std::string& outReason);
bool applyLogicalStep(int board[SIZE][SIZE], int stepNum, std::string& outLogEntry, int& outRow, int& outCol);

#endif