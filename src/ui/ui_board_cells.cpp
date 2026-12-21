#include "ui_board_cells.h"

/*
 * File: src/ui/ui_board_cells.cpp
 * Owner: Kareem Mohammed
 * Layer: Phase 2 raylib UI — Implementations
 *
 * Dependencies Included:
 *   - "ui_board_cells.h" (pulls in "raylib.h", "ui_theme.h", <string>)
 *
 * Functions Implemented Here:
 *   - drawBoardHighlightsAndCells
 *   - drawFeedbackToast
 */

void drawBoardHighlightsAndCells(const int board[9][9], const bool isGiven[9][9],
                                 int selectedRow, int selectedCol,
                                 int errorRow, int errorCol,
                                 int hintRow, int hintCol,
                                 Font font)
{
    font = getSafeFont(font);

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
                bgColor = ColorAlpha(COLOR_ERROR, 0.25f);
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
                Color textColor = COLOR_GIVEN_TEXT;
                if (isErrorCell)
                {
                    textColor = COLOR_ERROR;
                }
                else if (isHintCell)
                {
                    textColor = COLOR_HINT;
                }
                else if (!isGiven[r][c])
                {
                    textColor = COLOR_PLAYER_TEXT;
                }

                std::string text = std::to_string(board[r][c]);
                float fontSize = CELL_SIZE * 0.55f;
                drawCenteredText(font, text.c_str(),
                                 x + CELL_SIZE / 2.0f, y + CELL_SIZE / 2.0f,
                                 fontSize, textColor);
            }

            // 3. Selection / error border on top
            if (isErrorCell)
            {
                DrawRectangleLinesEx(cellRec, 3.0f, COLOR_ERROR);
            }
            else if (isSelectedCell)
            {
                DrawRectangleLinesEx(cellRec, 3.0f, COLOR_PRIMARY);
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

    font = getSafeFont(font);

    Color bgColor = isError ? COLOR_ERROR_BG : ColorAlpha(GREEN, 0.15f);
    Color borderColor = isError ? COLOR_ERROR : COLOR_HINT;
    Color textColor = isError ? COLOR_ERROR : COLOR_HINT;

    DrawRectangleRounded(bounds, 0.25f, 12, bgColor);
    DrawRectangleRoundedLinesEx(bounds, 0.25f, 12, 2.0f, borderColor);

    float fontSize = FONT_SIZE_BODY;
    Vector2 textSize = MeasureTextEx(font, feedbackMsg.c_str(), fontSize, TEXT_SPACING);
    if (textSize.x > bounds.width - 24.0f)
    {
        fontSize = FONT_SIZE_SMALL;
    }

    drawCenteredText(font, feedbackMsg.c_str(),
                     bounds.x + bounds.width / 2.0f,
                     bounds.y + bounds.height / 2.0f,
                     fontSize, textColor);
}
