#ifndef WIN_AND_INPUT_H
#define WIN_AND_INPUT_H
/*
File: src/core/win_and_input.h
 * Owner: Omar Mohamed
 * Layer: Core Engine — Win Check & Input Validation Declarations (NO raylib, NO cin/cout, NO globals)
 *
 * Dependencies Included:
 *   - <string>
 *
 * Functions to Declare Here:
 *   1. isBoardCompleteAndValid(const board[9][9]) -> bool
 *   2. validatePlayerName(rawName by value, cleanName by ref, errMsg by ref) -> bool
 *   3. parseAndValidateInt(rawText, minVal, maxVal by value, outNum by ref, errMsg by ref) -> bool
 */

#include <string>
using namespace std;

bool isBoardCompleteAndValid(const int board[9][9]);
bool validatePlayerName(string rawName, string &cleanName, string &errMsg);
bool parseAndValidateInt(string rawText, int minVal, int maxVal, int &outNum, string &errMsg);

#endif