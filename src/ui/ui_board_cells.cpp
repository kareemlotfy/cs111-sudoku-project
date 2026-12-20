#include "ui_board_cells.h"

/*
 * File: src/ui/ui_board_cells.cpp
 * Owner: Kareem Mohammed
 * Layer: Phase 2 raylib UI — Implementations
 *
 * Dependencies Included:
 *   - "ui_board_cells.h" (pulls in "raylib.h", "ui_theme.h", <string>)
 *
 * Dependency Functions Called:
 *   - From raylib.h:
 *       * DrawRectangle, DrawRectangleRounded, DrawRectangleLinesEx,
 *         DrawTextEx, MeasureTextEx, ColorAlpha
 *
 * Functions to Implement Here:
 *   - drawBoardHighlightsAndCells, drawFeedbackToast
 */

// Temporary fallbacks until ui_theme.h defines the shared grid geometry.
#ifndef GRID_X
#define GRID_X 60
#endif
#ifndef GRID_Y
#define GRID_Y 120
#endif
#ifndef CELL_SIZE
#define CELL_SIZE 64
#endif

void drawBoardHighlightsAndCells(const int board[9][9], const bool isGiven[9][9],
                                 int selectedRow, int selectedCol,
                                 int errorRow, int errorCol,
                                 int hintRow, int hintCol,
                                 Font font)
{
    bool hasSelection = (selectedRow >= 0 && selectedRow < 9 && selectedCol >= 0 && selectedCol < 9);
    int selectedVal = hasSelection ? board[selectedRow][selectedCol] : 0;

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            int x = GRID_X + c * CELL_SIZE;
            int y = GRID_Y + r * CELL_SIZE;
            Rectangle cellRec = { (float)x, (float)y, (float)CELL_SIZE, (float)CELL_SIZE };

            bool isErrorCell = (r == errorRow && c == errorCol);
            bool isHintCell = (r == hintRow && c == hintCol);
            bool isSelectedCell = (r == selectedRow && c == selectedCol);

            // 1. Background highlight (highest priority first)
            Color bgColor = BLANK;
            if (isErrorCell)
            {
                bgColor = ColorAlpha(RED, 0.25f);
            }
            else if (isHintCell)
            {
                bgColor = ColorAlpha(GREEN, 0.22f);
            }
            else if (isSelectedCell)
            {
                bgColor = ColorAlpha(SKYBLUE, 0.35f);
            }
            else if (selectedVal != 0 && board[r][c] == selectedVal)
            {
                bgColor = ColorAlpha(SKYBLUE, 0.22f);
            }
            else if (hasSelection)
            {
                bool sameRowOrCol = (r == selectedRow || c == selectedCol);
                bool sameBox = ((r / 3) == (selectedRow / 3) && (c / 3) == (selectedCol / 3));
                if (sameRowOrCol || sameBox)
                {
                    bgColor = ColorAlpha(SKYBLUE, 0.10f);
                }
            }

            if (bgColor.a > 0)
            {
                DrawRectangle(x, y, CELL_SIZE, CELL_SIZE, bgColor);
            }

            // 2. Centered digit (skip empty cells)
            if (board[r][c] != 0)
            {
                Color textColor = { 30, 41, 59, 255 }; // Dark slate for given clues
                if (isErrorCell)
                {
                    textColor = RED;
                }
                else if (isHintCell)
                {
                    textColor = DARKGREEN;
                }
                else if (!isGiven[r][c])
                {
                    textColor = { 37, 99, 235, 255 }; // Blue for player entries
                }

                std::string text = std::to_string(board[r][c]);
                float fontSize = CELL_SIZE * 0.55f;
                Vector2 textSize = MeasureTextEx(font, text.c_str(), fontSize, 1.0f);
                Vector2 pos = {
                    x + (CELL_SIZE - textSize.x) / 2.0f,
                    y + (CELL_SIZE - textSize.y) / 2.0f
                };
                DrawTextEx(font, text.c_str(), pos, fontSize, 1.0f, textColor);
            }

            // 3. Selection / error border on top
            if (isErrorCell)
            {
                DrawRectangleLinesEx(cellRec, 3.0f, RED);
            }
            else if (isSelectedCell)
            {
                DrawRectangleLinesEx(cellRec, 3.0f, BLUE);
            }
        }
    }
}

void drawFeedbackToast(Rectangle bounds, std::string feedbackMsg, bool isError, Font font)
{
    if (feedbackMsg.empty())
    {
        return;
    }

    Color bgColor = isError ? ColorAlpha(RED, 0.15f) : ColorAlpha(GREEN, 0.15f);
    Color borderColor = isError ? RED : DARKGREEN;
    Color textColor = isError ? RED : DARKGREEN;

    DrawRectangleRounded(bounds, 0.25f, 12, bgColor);
    DrawRectangleRoundedLinesEx(bounds, 0.25f, 12, 2.0f, borderColor);

    float fontSize = 18.0f;
    Vector2 textSize = MeasureTextEx(font, feedbackMsg.c_str(), fontSize, 1.0f);
    Vector2 pos = {
        bounds.x + (bounds.width - textSize.x) / 2.0f,
        bounds.y + (bounds.height - textSize.y) / 2.0f
    };
    DrawTextEx(font, feedbackMsg.c_str(), pos, fontSize, 1.0f, textColor);
}

void drawBoardNotes(const int board[9][9], const int notes[9][9], Font font)
{
    font = getSafeFont(font);

    const float subSize = CELL_SIZE / 3.0f;
    const float noteFontSize = 13.0f;
    const Color noteColor = COLOR_TEXT_MUTED;

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] != 0) continue; // Only draw notes on empty cells
            int mask = notes[r][c];
            if (mask == 0) continue;

            float cellX = (float)(GRID_X + c * CELL_SIZE);
            float cellY = (float)(GRID_Y + r * CELL_SIZE);

            for (int d = 1; d <= 9; d++)
            {
                if ((mask & (1 << d)) == 0) continue;

                int subRow = (d - 1) / 3;
                int subCol = (d - 1) % 3;
                std::string label = std::to_string(d);
                Vector2 sz = MeasureTextEx(font, label.c_str(), noteFontSize, 1.0f);
                Vector2 pos = {
                    cellX + subCol * subSize + (subSize - sz.x) / 2.0f,
                    cellY + subRow * subSize + (subSize - sz.y) / 2.0f
                };
                DrawTextEx(font, label.c_str(), pos, noteFontSize, 1.0f, noteColor);
            }
        }
    }
}