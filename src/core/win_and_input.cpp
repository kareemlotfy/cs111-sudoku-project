#include "win_and_input.h"
#include "board_utils.h"
#include "rules_and_hints.h"
/*
 * File: src/core/win_and_input.cpp
 * Owner: Omar Mohamed
 * Layer: Core Engine — Win Check & Input Validation Implementations (NO raylib, NO cin/cout)
 *
 * Dependencies Included:
 *   - "win_and_input.h"
 *   - "board_utils.h"     (Abdrahman)
 *   - "rules_and_hints.h" (Kareem)
 *
 * Dependency Functions Called:
 *   - From board_utils.h:
 *       * countEmptyCells(board)
 *   - From rules_and_hints.h:
 *       * isValidPlacement(board, row, col, val, conflictMsg)
 *
 * Functions to Implement Here:
 *   - isBoardCompleteAndValid (calls countEmptyCells & isValidPlacement)
 *   - validatePlayerName
 *   - parseAndValidateInt
 */


bool validatePlayerName(string rawName, string &cleanName, string &errMsg)
{
    bool hasNonSpace = false;

    if (rawName.size() > 16 || rawName.empty())
    {
        errMsg = "Name is invalid. Please make sure you enter (max. 16 characters) and try again.";
        return false; // Checks if user went over the character limit.
    }

    for (int i = 0; i < (int)rawName.size(); i++)
    {
        char c = rawName[i];

        bool isUpper = (c >= 'A' && c <= 'Z');
        bool isLower = (c >= 'a' && c <= 'z');
        bool isDigit = (c >= '0' && c <= '9');
        bool isAllowedSymbol = (c == ' ' || c == '_');

        if (!isUpper && !isLower && !isDigit && !isAllowedSymbol)
        {
            errMsg = "Name can only contain letters, numbers, spaces, and underscores.";
            return false; // Checks if the input is any of the allowed characters.
        }

        if (c != ' ')
        {
            hasNonSpace = true;
        }
    }

    if (!hasNonSpace)
    {
        errMsg = "Name cannot be spaces only.";
        return false;
    }

    cleanName = rawName;
    errMsg = "";
    return true;
}

bool parseAndValidateInt(string rawText, int minVal, int maxVal, int &outNum, string &errMsg)
{
    if (rawText.empty() || rawText.size() > 9)
    {
        errMsg = "Please enter a valid number.";
        return false;
    }

    for (int i = 0; i < (int)rawText.size(); i++)
    {
        if (rawText[i] < '0' || rawText[i] > '9')
        {
            errMsg = "Please enter digits only (0-9).";
            return false; // Checks if digit is between 0 and 9.
        }
    }

    int val = stoi(rawText);
    if (val < minVal || val > maxVal)
    {
        errMsg = "Number must be between " + to_string(minVal) + " and " + to_string(maxVal) + ".";
        return false;
    }

    outNum = val;
    errMsg = "";
    return true;
}

bool isBoardCompleteAndValid(const int board[9][9])
{
    // 1. Must have zero empty cells (reuses Abdrahman's countEmptyCells).
    if (countEmptyCells(board) != 0)
    {
        return false;
    }

    // 2. Every cell must satisfy row, column, and 3x3 box uniqueness
    //    (reuses Kareem's isValidPlacement, which skips the cell itself).
    string conflictMsg;
    for (int r = 0; r < SIZE; r++)
    {
        for (int c = 0; c < SIZE; c++)
        {
            if (!isValidPlacement(board, r, c, board[r][c], conflictMsg))
            {
                return false;
            }
        }
    }

    return true;
}