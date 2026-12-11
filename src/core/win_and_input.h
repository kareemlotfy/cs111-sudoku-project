#ifndef WIN_AND_INPUT_H
#define WIN_AND_INPUT_H

#include <string>

/*
- File: src/core/win_and_input.h
- Owner: Omar Mohamed
- Layer: Core Engine — Win Check & Input Validation Declarations (NO raylib, NO cin/cout, NO globals)
 */

// Verifies that all 81 cells are filled (1-9) and every row, column, and 3x3 box is valid.
// Parameters: board (const 9x9 grid)
// Returns: true if complete and valid, false otherwise.
bool isBoardCompleteAndValid(const int board[9][9]);

// Validates a player name, trims leading/trailing spaces into cleanName, or sets errMsg.
// Parameters: rawName (by value), cleanName (by reference), errMsg (by reference)
// Returns: true if valid, false otherwise.
bool validatePlayerName(std::string rawName, std::string& cleanName, std::string& errMsg);

// Parses a text string into an integer within [minVal, maxVal], or sets errMsg on failure.
// Parameters: rawText, minVal, maxVal (by value), outNum, errMsg (by reference)
// Returns: true if valid integer in range, false otherwise.
bool parseAndValidateInt(std::string rawText, int minVal, int maxVal, int& outNum, std::string& errMsg);

#endif