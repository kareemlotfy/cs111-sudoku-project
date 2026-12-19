#include "ui_layout.h"

/*
 * File: src/ui/ui_layout.cpp
 * Owner: Mostafa Al Zarka
 * Layer: Phase 2 raylib UI — Implementations
 *
 * Dependencies Included:
 *   - "ui_layout.h" (pulls in "raylib.h", "ui_theme.h", <string>)
 *
 * Dependency Functions Called:
 *   - From raylib.h:
 *       * ClearBackground, DrawRectangleRounded, DrawRectangleRoundedLinesEx,
 *         DrawLine, DrawLineEx, DrawTextEx, MeasureTextEx, ColorBrightness,
 *         ColorAlpha, GetMousePosition, CheckCollisionPointRec, GetFontDefault
 *   - Internal:
 *       * drawRoundedButton(...) called inside drawStartScreen(...)
 *
 * Functions to Implement Here:
 *   - drawRoundedButton, drawStartScreen, drawBoardGridAndLabels
 */

// ===========================================================================
// Small helpers used only inside this file ("static" = private to this file,
// so their names can never clash with a teammate's function).
// ===========================================================================

// If the .ttf font failed to load, its texture id is 0. Drawing with it would
// show nothing, so we fall back to raylib's built-in font instead (no crash).
static Font safeFont(Font font)
{
    if (font.texture.id == 0)
    {
        return GetFontDefault();
    }
    return font;
}

// Draws text so that its CENTER is at (centerX, centerY).
// MeasureTextEx tells us how wide/tall the text is, then we move it back by half.
static void drawTextCentered(Font font, std::string text, float centerX, float centerY,
                             float fontSize, Color color)
{
    Vector2 size = MeasureTextEx(font, text.c_str(), fontSize, TEXT_SPACING);
    Vector2 pos = { centerX - size.x / 2.0f, centerY - size.y / 2.0f };
    DrawTextEx(font, text.c_str(), pos, fontSize, TEXT_SPACING, color);
}

// Draws one legend entry: a small tinted badge with a sample digit "5",
// then its label. Returns the x where the NEXT legend entry should start.
static float drawLegendItem(Font font, Color color, std::string label, float x, float centerY)
{
    Rectangle badge = { x, centerY - 10.0f, 20.0f, 20.0f };
    DrawRectangleRounded(badge, 0.3f, 8, ColorAlpha(color, 0.15f));
    drawTextCentered(font, "5", badge.x + 10.0f, centerY, FONT_SIZE_SMALL, color);

    Vector2 labelSize = MeasureTextEx(font, label.c_str(), FONT_SIZE_SMALL, TEXT_SPACING);
    Vector2 labelPos = { x + 28.0f, centerY - labelSize.y / 2.0f };
    DrawTextEx(font, label.c_str(), labelPos, FONT_SIZE_SMALL, TEXT_SPACING, COLOR_TEXT_MUTED);

    return x + 28.0f + labelSize.x + 26.0f;
}

// ===========================================================================
// 1. drawRoundedButton — reusable pill button (also used by Omar & Abdrahman)
// ===========================================================================
void drawRoundedButton(Rectangle bounds, std::string label, bool isHovered, bool isPrimary, Font font)
{
    font = safeFont(font);

    // Pick the colors: primary = filled blue, secondary = white with a border.
    Color fillColor = COLOR_CARD;
    Color textColor = COLOR_TEXT;
    if (isPrimary)
    {
        fillColor = COLOR_PRIMARY;
        textColor = COLOR_PRIMARY_TEXT;
    }

    // Hover tint: ColorBrightness lightens (> 0) or darkens (< 0) a color.
    if (isHovered)
    {
        if (isPrimary)
        {
            fillColor = ColorBrightness(fillColor, 0.15f);   // lighter blue
        }
        else
        {
            fillColor = ColorBrightness(fillColor, -0.06f);  // light gray
        }
    }

    // roundness 0.5 = ends are half rounded -> modern "pill" shape.
    DrawRectangleRounded(bounds, 0.5f, 12, fillColor);
    if (!isPrimary)
    {
        DrawRectangleRoundedLinesEx(bounds, 0.5f, 12, 1.5f, COLOR_CARD_BORDER);
    }

    // Text size follows the button height, but never bigger than a heading.
    float fontSize = bounds.height * 0.42f;
    if (fontSize > FONT_SIZE_HEADING)
    {
        fontSize = FONT_SIZE_HEADING;
    }
    drawTextCentered(font, label, bounds.x + bounds.width / 2.0f, bounds.y + bounds.height / 2.0f,
                     fontSize, textColor);
}

// ===========================================================================
// 2. drawStartScreen — welcome card, rules, difficulty pills, error, Start
//    (The Player Name and Custom text boxes are drawn on top by Omar's
//     drawTextInputBox, at START_NAME_BOX and START_CUSTOM_BOX.)
// ===========================================================================
void drawStartScreen(std::string playerName, std::string customText, int selectedDiff,
                     std::string errMsg, Font font)
{
    font = safeFont(font);
    Vector2 mouse = GetMousePosition();

    ClearBackground(COLOR_BACKGROUND);

    // --- The white card in the middle of the window ---
    DrawRectangleRounded(START_CARD, 0.06f, 12, COLOR_CARD);
    DrawRectangleRoundedLinesEx(START_CARD, 0.06f, 12, 1.5f, COLOR_CARD_BORDER);

    float centerX = START_CARD.x + START_CARD.width / 2.0f;
    float left = START_NAME_BOX.x;                 // all content lines up with the text boxes
    float right = START_NAME_BOX.x + START_NAME_BOX.width;

    // --- Title ---
    drawTextCentered(font, "Sudoku", centerX, 92.0f, FONT_SIZE_TITLE, COLOR_TEXT);
    drawTextCentered(font, "CS111 Term Project - raylib Edition", centerX, 132.0f,
                     FONT_SIZE_SMALL, COLOR_TEXT_MUTED);

    // --- Rules (one line each) ---
    DrawTextEx(font, "How to play", { left, 166.0f }, FONT_SIZE_HEADING, TEXT_SPACING, COLOR_TEXT);
    std::string rules[5] = {
        "1. Fill every row, column and 3x3 box with the digits 1-9.",
        "2. Click a cell, then type 1-9 or use the number pad.",
        "3. Backspace, Delete or 0 erases a number you entered.",
        "4. Dark numbers are fixed clues and cannot be changed.",
        "5. Stuck? Use Hint or the Step-by-Step Solver."
    };
    for (int i = 0; i < 5; i++)
    {
        Vector2 pos = { left, 200.0f + i * 26.0f };
        DrawTextEx(font, rules[i].c_str(), pos, FONT_SIZE_SMALL, TEXT_SPACING, COLOR_TEXT_MUTED);
    }

    // --- Player name label (the box itself is Omar's drawTextInputBox) ---
    DrawTextEx(font, "Player name", { left, START_NAME_BOX.y - 26.0f }, FONT_SIZE_BODY,
               TEXT_SPACING, COLOR_TEXT);
    if (!playerName.empty())
    {
        std::string greeting = "Welcome, " + playerName + "!";
        Vector2 size = MeasureTextEx(font, greeting.c_str(), FONT_SIZE_SMALL, TEXT_SPACING);
        Vector2 pos = { right - size.x, START_NAME_BOX.y - 24.0f };
        DrawTextEx(font, greeting.c_str(), pos, FONT_SIZE_SMALL, TEXT_SPACING, COLOR_PRIMARY);
    }

    // --- Difficulty pills (the selected one is drawn as a primary button) ---
    DrawTextEx(font, "Difficulty (empty cells)", { left, START_DIFF_PILLS[0].y - 26.0f },
               FONT_SIZE_BODY, TEXT_SPACING, COLOR_TEXT);
    std::string pillLabels[4] = { "Easy 40", "Medium 48", "Hard 55", "Custom" };
    for (int i = 0; i < 4; i++)
    {
        bool hovered = CheckCollisionPointRec(mouse, START_DIFF_PILLS[i]);
        bool selected = (i == selectedDiff);
        drawRoundedButton(START_DIFF_PILLS[i], pillLabels[i], hovered, selected, font);
    }

    // --- Custom count label (dark when Custom is selected, gray otherwise) ---
    Color customLabelColor = COLOR_TEXT_MUTED;
    if (selectedDiff == DIFF_CUSTOM)
    {
        customLabelColor = COLOR_TEXT;
    }
    DrawTextEx(font, "Custom empty cells (40-64)", { left, START_CUSTOM_BOX.y - 26.0f },
               FONT_SIZE_BODY, TEXT_SPACING, customLabelColor);

    // --- Small summary on the right: how many cells this puzzle will remove ---
    std::string summary = "";
    if (selectedDiff == DIFF_EASY)
    {
        summary = "This puzzle: " + std::to_string(EMPTY_EASY) + " empty cells";
    }
    else if (selectedDiff == DIFF_MEDIUM)
    {
        summary = "This puzzle: " + std::to_string(EMPTY_MEDIUM) + " empty cells";
    }
    else if (selectedDiff == DIFF_HARD)
    {
        summary = "This puzzle: " + std::to_string(EMPTY_HARD) + " empty cells";
    }
    else if (selectedDiff == DIFF_CUSTOM)
    {
        // Only repeat customText if it is all digits (Omar's validator checks the range).
        bool onlyDigits = !customText.empty();
        for (int i = 0; i < (int)customText.size(); i++)
        {
            if (customText[i] < '0' || customText[i] > '9')
            {
                onlyDigits = false;
            }
        }
        if (onlyDigits)
        {
            summary = "This puzzle: " + customText + " empty cells";
        }
        else
        {
            summary = "Type a number from 40 to 64";
        }
    }
    if (!summary.empty())
    {
        Vector2 size = MeasureTextEx(font, summary.c_str(), FONT_SIZE_SMALL, TEXT_SPACING);
        Vector2 pos = { right - size.x, START_CUSTOM_BOX.y - 24.0f };
        DrawTextEx(font, summary.c_str(), pos, FONT_SIZE_SMALL, TEXT_SPACING, COLOR_TEXT_MUTED);
    }

    // --- Inline error banner (only when there is an error message) ---
    if (!errMsg.empty())
    {
        Rectangle banner = { left, START_CUSTOM_BOX.y + START_CUSTOM_BOX.height + 14.0f,
                             START_NAME_BOX.width, 44.0f };
        DrawRectangleRounded(banner, 0.3f, 12, COLOR_ERROR_BG);
        drawTextCentered(font, errMsg, banner.x + banner.width / 2.0f, banner.y + banner.height / 2.0f,
                         FONT_SIZE_SMALL, COLOR_ERROR);
    }

    // --- Start button ---
    bool startHovered = CheckCollisionPointRec(mouse, START_BUTTON);
    drawRoundedButton(START_BUTTON, "Start Game", startHovered, true, font);
}

// ===========================================================================
// 3. drawBoardGridAndLabels — card outline, 1-9 labels, grid lines, legend
//    Called AFTER Kareem's drawBoardHighlightsAndCells, so the lines are on top.
// ===========================================================================
void drawBoardGridAndLabels(int gridX, int gridY, int cellSize, Font font)
{
    font = safeFont(font);

    float x0 = (float)gridX;                 // top-left corner of the board
    float y0 = (float)gridY;
    float boardSize = 9.0f * cellSize;       // the board is 9 cells wide and tall

    // --- 1. Card outline around labels + board + legend ---
    // Only the BORDER is drawn, not a white fill: this function runs after the
    // cells are drawn, so a fill would cover all of Kareem's highlights and digits.
    Rectangle card = { x0 - 44.0f, y0 - 40.0f, boardSize + 60.0f, boardSize + 84.0f };
    DrawRectangleRoundedLinesEx(card, 0.04f, 12, 1.5f, COLOR_CARD_BORDER);

    // --- 2. Thin 1 px lines between cells ---
    // Lines 0, 3, 6 and 9 are skipped here: the bold loop below draws them.
    for (int i = 1; i < 9; i++)
    {
        if (i % 3 == 0)
        {
            continue;
        }
        int offset = i * cellSize;
        DrawLine(gridX + offset, gridY, gridX + offset, gridY + 9 * cellSize, COLOR_GRID_THIN); // vertical
        DrawLine(gridX, gridY + offset, gridX + 9 * cellSize, gridY + offset, COLOR_GRID_THIN); // horizontal
    }

    // --- 3. Bold 3 px lines around every 3x3 box (i = 0, 3, 6, 9) ---
    // The lines start/end 1.5 px further out so the outer corners are filled in.
    for (int i = 0; i <= 9; i += 3)
    {
        float offset = i * (float)cellSize;
        DrawLineEx({ x0 + offset, y0 - 1.5f }, { x0 + offset, y0 + boardSize + 1.5f }, 3.0f, COLOR_GRID_BOLD);
        DrawLineEx({ x0 - 1.5f, y0 + offset }, { x0 + boardSize + 1.5f, y0 + offset }, 3.0f, COLOR_GRID_BOLD);
    }

    // --- 4. Row labels 1-9 on the left, column labels 1-9 on top ---
    for (int i = 0; i < 9; i++)
    {
        std::string number = std::to_string(i + 1);
        float middle = i * cellSize + cellSize / 2.0f;   // center of row/column i
        drawTextCentered(font, number, x0 - 22.0f, y0 + middle, FONT_SIZE_BODY, COLOR_TEXT_MUTED); // row
        drawTextCentered(font, number, x0 + middle, y0 - 22.0f, FONT_SIZE_BODY, COLOR_TEXT_MUTED); // column
    }

    // --- 5. Legend under the board ---
    float legendY = y0 + boardSize + 22.0f;
    float x = x0;
    x = drawLegendItem(font, COLOR_GIVEN_TEXT, "Given clue", x, legendY);
    x = drawLegendItem(font, COLOR_PLAYER_TEXT, "Your number", x, legendY);
    x = drawLegendItem(font, COLOR_HINT, "Hint", x, legendY);
    drawLegendItem(font, COLOR_ERROR, "Conflict", x, legendY);
}
