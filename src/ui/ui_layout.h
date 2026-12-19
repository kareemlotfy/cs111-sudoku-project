#ifndef UI_LAYOUT_H
#define UI_LAYOUT_H

#include "raylib.h"
#include "ui_theme.h"
#include <string>

/*
 * File: src/ui/ui_layout.h
 * Owner: Mostafa Al Zarka
 * Layer: Phase 2 raylib UI — Reusable Buttons, Start Screen & 9x9 Grid Structure
 *
 * Dependencies Included:
 *   - "raylib.h"
 *   - "ui_theme.h"
 *   - <string>
 *
 * Functions to Declare Here:
 *   1. drawRoundedButton(bounds, label, isHovered, isPrimary, font by value) -> void
 *   2. drawStartScreen(playerName, customText, selectedDiff, errMsg, font by value) -> void
 *   3. drawBoardGridAndLabels(gridX, gridY, cellSize, font by value) -> void
 */

// Draws one rounded "pill" button with a centered label.
// isHovered -> slightly lighter/darker color, isPrimary -> filled blue style.
void drawRoundedButton(Rectangle bounds, std::string label, bool isHovered, bool isPrimary, Font font);

// Draws the whole Start Screen: welcome card, rules, labels, difficulty pills,
// error banner and Start button. (Omar's drawTextInputBox draws the two text
// boxes on top, at START_NAME_BOX and START_CUSTOM_BOX from ui_theme.h.)
// selectedDiff is DIFF_EASY, DIFF_MEDIUM, DIFF_HARD or DIFF_CUSTOM.
void drawStartScreen(std::string playerName, std::string customText, int selectedDiff,
                     std::string errMsg, Font font);

// Draws the board card outline, 1-9 row/column labels, thin cell lines,
// bold 3x3 box lines and the legend under the board.
// Call it AFTER drawBoardHighlightsAndCells so the lines stay on top.
void drawBoardGridAndLabels(int gridX, int gridY, int cellSize, Font font);

#endif