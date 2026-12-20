#ifndef UI_BOARD_CELLS_H
#define UI_BOARD_CELLS_H

#include "raylib.h"
#include "ui_theme.h"
#include <string>

/*
 * File: src/ui/ui_board_cells.h
 * Owner: Kareem Mohammed
 * Layer: Phase 2 raylib UI — Crosshair/Same-Digit Cell Highlights, Digits & Feedback Toast
 *
 * Dependencies Included:
 *   - "raylib.h"
 *   - "ui_theme.h"
 *   - <string>
 *
 * Functions to Declare Here:
 *   1. drawBoardHighlightsAndCells(const board[9][9], const isGiven[9][9], selectedRow, selectedCol, errorRow, errorCol, hintRow, hintCol, font by value) -> void
 *   2. drawFeedbackToast(bounds, feedbackMsg, isError, font by value) -> void
 */

void drawBoardHighlightsAndCells(const int board[9][9], const bool isGiven[9][9],
                                 int selectedRow, int selectedCol,
                                 int errorRow, int errorCol,
                                 int hintRow, int hintCol,
                                 Font font);

void drawFeedbackToast(Rectangle bounds, std::string feedbackMsg, bool isError, Font font);

// Draws the 3x3 candidate notes (digits 1-9) inside each empty cell.
void drawBoardNotes(const int board[9][9], const int notes[9][9], Font font);

#endif