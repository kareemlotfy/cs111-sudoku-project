#ifndef WIN_AND_INPUT_H
#define WIN_AND_INPUT_H

#include <string>
using namespace std;

bool isBoardCompleteAndValid(const int board[9][9]);
bool validatePlayerName(string rawName, string &cleanName, string &errMsg);
bool parseAndValidateInt(string rawText, int minVal, int maxVal, int &outNum, string &errMsg);

#endif