#include "rules_and_hints.h"
#include "cell_helpers.h"

/*
 * File: src/core/rules_and_hints.cpp
 * Owner: Kareem Mohammed
 * Layer: Core Engine — Rules, Moves, Erase & Hint Implementations (NO raylib, NO cin/cout)
 *
 * Dependencies Included:
 *   - "rules_and_hints.h"
 *   - "cell_helpers.h" (Mostafa)
 *
 * Dependency Functions Called:
 *   - From cell_helpers.h:
 *       * isValidCoordAndValue(row, col, val)
 *       * isCellEditable(isGiven, row, col)
 *
 * Functions to Implement Here:
 *   - isValidPlacement (must ignore cell (row, col) itself when modifying an existing player entry!)
 *   - applyPlayerMove (calls isCellEditable, isValidPlacement)
 *   - erasePlayerCell (calls isCellEditable)
 *   - provideHint (calls isValidPlacement if checking candidate safety)
 */

bool isValidPlacement(const int board[9][9], int row, int col, int val, std::string &conflictMsg)
{
    if (!isValidCoordAndValue(row, col, val))
    {
        conflictMsg = "Invalid row, column, or value.";
        return false;
    }
    for (int c = 0; c < 9; c++)
    {
        if (c == col)
            continue; // skip the cell itself
        if (board[row][c] == val)
        {
            conflictMsg = "Conflict: number already exists in this row.";
            return false;
        }
    }
    for (int r = 0; r < 9; r++)
    {
        if (r == row)
            continue; // skip the cell itself
        if (board[r][col] == val)
        {
            conflictMsg = "Conflict: number already exists in this column.";
            return false;
        }
    }
    // get the top left corner of the box
    int boxStartRow = (row / 3) * 3;
    int boxStartCol = (col / 3) * 3;

    for (int r = boxStartRow; r < boxStartRow + 3; r++)
    {
        for (int c = boxStartCol; c < boxStartCol + 3; c++)
        {
            if (r == row && c == col)
                continue; // skip the cell itself
            if (board[r][c] == val)
            {
                conflictMsg = "Conflict: number already exists in this 3x3 box.";
                return false;
            }
        }
    }

    conflictMsg = "";
    return true;
}
bool applyPlayerMove(int board[9][9], const bool isGiven[9][9], int row, int col, int val, int &moveCount, std::string &feedbackMsg)
{
    // Check if this a valid number, row and column.
    if (!isValidCoordAndValue(row, col, val))
    {
        feedbackMsg = "Row/Col must be 0-8 and value 1-9.";
        return false;
    }
    // Check if this cell can be edited.
    if (!isCellEditable(isGiven, row, col))
    {
        feedbackMsg = "Cannot overwrite a given clue.";
        return false;
    }
    // Check if this value is valid, not already available in a row,column or box. Returns the feedbackMsg as it is a call by ref argument.
    if (!isValidPlacement(board, row, col, val, feedbackMsg))
    {
        return false;
    }

    // If it passed all previous conditions, so it is a valid play. Apply the play
    board[row][col] = val;
    moveCount++;
    feedbackMsg = "Placed " + std::to_string(val) + ".";
    return true;
}
bool erasePlayerCell(int board[9][9], const bool isGiven[9][9], int row, int col, std::string &feedbackMsg)
{
    // Check if this cell can be cleared.
    if (!isCellEditable(isGiven, row, col))
    {
        feedbackMsg = "Cannot erase a given clue or invalid cell.";
        return false;
    }

    // Clears the cell.
    board[row][col] = 0;
    feedbackMsg = "Cell erased.";
    return true;
}

bool provideHint(int board[9][9], const int solution[9][9], const bool isGiven[9][9], int &hintCount, int &outRow, int &outCol, int &outVal, std::string &hintMsg)
{
    std::string dummyMsg = "";
    outRow = -1;
    outCol = -1;
    outVal = 0;

    // 1. Check if the player entered an earlier wrong move that differs from the solution.
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (!isGiven[r][c] && board[r][c] != 0 && board[r][c] != solution[r][c])
            {
                outRow = r;
                outCol = c;
                outVal = board[r][c];
                hintMsg = "Your entry at (" + std::to_string(r + 1) + ", " + std::to_string(c + 1) +
                          ") conflicts with the solution! Erase it first.";
                return false;
            }
        }
    }

    // 2. Check on every row and column in the board for an empty cell to fill.
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            // If this cell is empty and not a starting given cell:
            if (board[r][c] == 0 && !isGiven[r][c])
            {
                // Gets the correct value of this empty cell from the solution board.
                int candidate = solution[r][c];
                if (isValidPlacement(board, r, c, candidate, dummyMsg))
                {
                    // Inserts the hint in the board.
                    board[r][c] = candidate;
                    hintCount++;
                    outRow = r;
                    outCol = c;
                    outVal = candidate;
                    hintMsg = "Hint: placed " + std::to_string(candidate) + " at (" + std::to_string(r + 1) + ", " + std::to_string(c + 1) + ").";
                    return true;
                }
            }
        }
    }

    hintMsg = "No empty cells left for a hint.";
    return false;
}