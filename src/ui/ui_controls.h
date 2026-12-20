#ifndef UI_CONTROLS_H
#define UI_CONTROLS_H

#include "raylib.h"
#include "ui_theme.h"
#include <string>
#include <vector>

/*
 * File: src/ui/ui_controls.h
 * Owner: Omar Mohamed
 * Layer: Phase 2 raylib UI — Interactive Input Boxes, Number Pad & Event Controller
 *
 * Dependencies Included:
 *   - "raylib.h"
 *   - "ui_theme.h"
 *   - <string>, <vector>
 *
 * Functions to Declare Here:
 *   1. drawTextInputBox(bounds, text, placeholder, isFocused, font by value) -> void
 *   2. drawNumberPadAndActions(panelOrigin, mousePos, font by value) -> void
 *   3. handleStartScreenInput(playerName, customText, emptyTarget, screenState, errMsg by ref) -> bool
 *   4. handleGameInput(board, solution, isGiven, selectedRow, selectedCol, moveCount, hintCount, feedbackMsg, solverLog, screenState by ref) -> void
 */

void drawTextInputBox(Rectangle bounds, std::string text, std::string placeholder, bool isFocused, Font font);
void drawNumberPadAndActions(Vector2 panelOrigin, Vector2 mousePos, bool notesMode, Font font);

// Returns true when the player clicks Start Game with valid inputs.
bool handleStartScreenInput(std::string &playerName, std::string &customText,
                            int &selectedDiff, int &activeField,
                            int &emptyTarget, ScreenState &screenState,
                            std::string &errMsg);

// Processes board clicks, keyboard input, number pad, user notes mode, solver actions, and modal buttons.
void handleGameInput(int board[9][9], const int solution[9][9], const bool isGiven[9][9],
                     int userNotes[9][9], int solverNotes[9][9], bool &notesMode,
                     int &selectedRow, int &selectedCol,
                     int &errorRow, int &errorCol,
                     int &hintRow, int &hintCol,
                     float &errorTimer, float &hintTimer,
                     int &moveCount, int &hintCount, int &stepCount,
                     std::string &feedbackMsg, bool &feedbackIsError,
                     std::vector<std::string> &solverLog, float &logScrollOffset,
                     bool &autoSolving, float &autoSolveTimer,
                     ScreenState &screenState, bool &shouldExitApp,
                     Vector2 panelOrigin);

#endif