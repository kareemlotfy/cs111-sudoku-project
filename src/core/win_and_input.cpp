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

    for (size_t i = 0; i < rawName.size(); i++)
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

    for (size_t i = 0; i < rawText.size(); i++)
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

// Helper: checks that a 9-cell unit (mode 0 = row, 1 = col, 2 = 3x3 box) has digits 1..9 once each.
static bool isUnitCompleteAndValid(const int board[SIZE][SIZE], int unitIdx, int mode)
{
    bool seen[10] = {false};
    for (int i = 0; i < SIZE; i++)
    {
        int r = (mode == 0) ? unitIdx : (mode == 1) ? i : BOX[unitIdx][0] + i / 3;
        int c = (mode == 0) ? i : (mode == 1) ? unitIdx : BOX[unitIdx][1] + i % 3;
        int num = board[r][c];
        if (num < 1 || num > 9 || seen[num])
            return false;
        seen[num] = true;
    }
    return true;
}

bool isBoardCompleteAndValid(const int board[9][9])
{
    for (int idx = 0; idx < SIZE; idx++)
    {
        if (!isUnitCompleteAndValid(board, idx, 0) ||
            !isUnitCompleteAndValid(board, idx, 1) ||
            !isUnitCompleteAndValid(board, idx, 2))
        {
            return false;
        }
    }
    return true;
}