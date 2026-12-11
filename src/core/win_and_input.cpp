#include "win_and_input.h"

/*
- File: src/core/win_and_input.cpp
- Owner: Omar Mohamed
- Layer: Core Engine — Win Check & Input Validation Implementations (NO raylib, NO cin/cout, NO globals)
 */

// Validates a player name, trims leading/trailing spaces into cleanName, or sets errMsg.
// Parameters: rawName (by value), cleanName (by reference), errMsg (by reference)
// Returns: true if valid, false otherwise.
bool validatePlayerName(std::string rawName, std::string& cleanName, std::string& errMsg) {
    int first = -1;
    int last = -1;
    for (int i = 0; i < static_cast<int>(rawName.size()); i++) {
        if (rawName[i] != ' ') {
            if (first == -1) first = i;
            last = i;
        }
    }

    if (first == -1) {
        errMsg = "Player name cannot be empty or spaces only.";
        return false;
    }

    std::string trimmed = rawName.substr(first, last - first + 1);
    if (trimmed.size() > 16) {
        errMsg = "Name is invalid. Please make sure you enter (max. 16 characters) and try again.";
        return false;
    }

    for (int i = 0; i < static_cast<int>(trimmed.size()); i++) {
        char c = trimmed[i];
        bool isUpper = (c >= 'A' && c <= 'Z');
        bool isLower = (c >= 'a' && c <= 'z');
        bool isDigit = (c >= '0' && c <= '9');
        bool isAllowedSymbol = (c == ' ' || c == '_');

        if (!isUpper && !isLower && !isDigit && !isAllowedSymbol) {
            errMsg = "Only letters, numbers, spaces, and '_' are allowed.";
            return false;
        }
    }

    cleanName = trimmed;
    errMsg.clear();
    return true;
}

// Parses a text string into an integer within [minVal, maxVal], or sets errMsg on failure.
// Parameters: rawText, minVal, maxVal (by value), outNum, errMsg (by reference)
// Returns: true if valid integer in range, false otherwise.
bool parseAndValidateInt(std::string rawText, int minVal, int maxVal, int& outNum, std::string& errMsg) {
    if (rawText.empty() || rawText.size() > 9) {
        errMsg = "Please enter a valid number.";
        return false;
    }

    for (int i = 0; i < static_cast<int>(rawText.size()); i++) {
        if (rawText[i] < '0' || rawText[i] > '9') { // Checks if digit is between 0 and 9.
            errMsg = "Please enter digits only.";
            return false;
        }
    }

    int val = std::stoi(rawText);
    if (val < minVal || val > maxVal) {
        errMsg = "Value must be between " + std::to_string(minVal) + " and " + std::to_string(maxVal) + ".";
        return false;
    }

    outNum = val;
    errMsg.clear();
    return true;
}

// Verifies that all 81 cells are filled (1-9) and every row, column, and 3x3 box is valid.
// Parameters: board (const 9x9 grid)
// Returns: true if complete and valid, false otherwise.
bool isBoardCompleteAndValid(const int board[9][9]) {
    const int SIZE = 9;
    const int BOX[9][2] = {
        {0, 0}, {0, 3}, {0, 6}, // Top row of boxes (0, 1, 2)
        {3, 0}, {3, 3}, {3, 6}, // Middle row of boxes (3, 4, 5)
        {6, 0}, {6, 3}, {6, 6}  // Bottom row of boxes (6, 7, 8)
    };

    // Checks if rows are valid.
    for (int r = 0; r < SIZE; r++) {
        bool seen[10] = {false};
        for (int c = 0; c < SIZE; c++) {
            int num = board[r][c];
            if (num < 1 || num > 9 || seen[num])
                return false;
            seen[num] = true;
        }
    }

    // Checks if columns are valid.
    for (int c = 0; c < SIZE; c++) {
        bool seen[10] = {false};
        for (int r = 0; r < SIZE; r++) {
            int num = board[r][c];
            if (num < 1 || num > 9 || seen[num])
                return false;
            seen[num] = true;
        }
    }

    // Checks all 9 boxes.
    for (int b = 0; b < SIZE; b++) {
        bool seen[10] = {false};
        int startRow = BOX[b][0];
        int startColumn = BOX[b][1];

        for (int r = startRow; r < startRow + 3; r++) {
            for (int c = startColumn; c < startColumn + 3; c++) {
                int num = board[r][c];
                if (num < 1 || num > 9 || seen[num])
                    return false;
                seen[num] = true;
            }
        }
    }

    return true;
}