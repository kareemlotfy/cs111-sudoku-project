/*
 * File: src/core/generator_solver.h
 * Owner: Ahmed Ismail (Very Advanced - CP)
 * Layer: Core Engine — Random Generator, Carver & Step-by-Step Logical Solver (NO raylib, NO cin/cout, NO globals)
 *
 * Dependencies:
 *   - <string>
 *   - board_utils.h     (Abdrahman — initializeBoard, copyBoard, countEmptyCells, isEmptyCountInRange)
 *   - rules_and_hints.h (Kareem — isValidPlacement)
 *
 * Used By:
 *   - src/ui/ui_controls.cpp (Omar)
 *   - src/main.cpp           (Omar)
 *
 * Functions to Declare Here:
 *   1. generateCompleteBoard(solution[9][9]) -> bool
 *   2. createPuzzle(const solution[9][9], board[9][9], isGiven[9][9], emptyTarget by value) -> void
 *   3. findNextLogicalStep(const board[9][9], outRow, outCol, outVal, outReason by ref) -> bool
 *   4. applyLogicalStep(board[9][9], stepNum, outLogEntry, outRow, outCol by ref) -> bool
 */
