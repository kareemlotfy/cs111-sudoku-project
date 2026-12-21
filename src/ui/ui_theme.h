#ifndef UI_THEME_H
#define UI_THEME_H

#include "raylib.h"

/*
 * File: src/ui/ui_theme.h
 * Owner: Mostafa Al Zarka (with Ahmed Ismail)
 * Layer: Phase 2 raylib UI — Shared Visual Constants & Layout Geometry
 *
 * Dependencies Included:
 *   - "raylib.h"
 *
 * Used By:
 *   - ALL files in src/ui/ (ui_app_solver, ui_layout, ui_board_cells, ui_controls, ui_header_modals)
 *   - src/main.cpp (Phase 2)
 *
 * Shared Constants Defined Here (lock once before Phase 2 starts!):
 *   - Window dimensions (1200 x 780)
 *   - 9x9 Grid origin & cell size (GRID_X, GRID_Y, CELL_SIZE)
 *   - 2026 Modern Color Palette (clean light theme)
 *   - Font sizes & spacing constants
 *   - Difficulty presets (empty-cell counts) + Start Screen widget positions
 *   - ScreenState enum (START, PLAYING, VICTORY, CONFIRM_EXIT)
 *
 * Everything here is a constant (const / #define / enum) — no global variables.
 */

// ---------------------------------------------------------------------------
// 1. Window size
// ---------------------------------------------------------------------------
#define SCREEN_WIDTH  1200
#define SCREEN_HEIGHT 780

// ---------------------------------------------------------------------------
// 2. 9x9 grid geometry (top-left corner of cell (0,0) and the size of one cell)
//    These are #define (not const int) because ui_board_cells.cpp checks
//    "#ifndef GRID_X" to decide whether it needs its own fallback values.
//    The whole board is 9 * CELL_SIZE = 576 px wide and tall.
// ---------------------------------------------------------------------------
#define GRID_X    60
#define GRID_Y    120
#define CELL_SIZE 64

// ---------------------------------------------------------------------------
// 3. Color palette (clean modern light theme)
// ---------------------------------------------------------------------------
const Color COLOR_BACKGROUND   = { 241, 245, 249, 255 }; // page background (soft slate)
const Color COLOR_CARD         = { 255, 255, 255, 255 }; // white cards
const Color COLOR_CARD_BORDER  = { 203, 213, 225, 255 }; // soft card outline
const Color COLOR_TEXT         = {  30,  41,  59, 255 }; // main dark text
const Color COLOR_TEXT_MUTED   = { 100, 116, 139, 255 }; // labels, hints, secondary text
const Color COLOR_GRID_THIN    = { 203, 213, 225, 255 }; // 1 px lines between cells
const Color COLOR_GRID_BOLD    = {  51,  65,  85, 255 }; // 3 px lines around each 3x3 box
const Color COLOR_PRIMARY      = {  37,  99, 235, 255 }; // main buttons / selected pill
const Color COLOR_PRIMARY_TEXT = { 255, 255, 255, 255 }; // text on a primary button
// Digit colors — the same values Kareem uses in ui_board_cells.cpp, so the legend matches the board:
const Color COLOR_GIVEN_TEXT   = {  30,  41,  59, 255 }; // locked starting clues (dark slate)
const Color COLOR_PLAYER_TEXT  = {  37,  99, 235, 255 }; // numbers the player typed (blue)
const Color COLOR_HINT         = {   0, 117,  44, 255 }; // hint / solver placement (raylib DARKGREEN)
const Color COLOR_ERROR        = { 230,  41,  55, 255 }; // conflicts and error messages (raylib RED)
const Color COLOR_ERROR_BG     = { 254, 226, 226, 255 }; // light red background for error banners

// ---------------------------------------------------------------------------
// 4. Font sizes and letter spacing (used with DrawTextEx / MeasureTextEx)
// ---------------------------------------------------------------------------
const float FONT_SIZE_TITLE   = 44.0f;
const float FONT_SIZE_HEADING = 22.0f;
const float FONT_SIZE_BODY    = 18.0f;
const float FONT_SIZE_SMALL   = 15.0f;
const float TEXT_SPACING      = 1.0f;

// ---------------------------------------------------------------------------
// 5. Difficulty presets (number of EMPTY cells, allowed range is 40..64)
//    selectedDiff on the Start Screen is one of DIFF_EASY .. DIFF_CUSTOM.
// ---------------------------------------------------------------------------
const int DIFF_EASY   = 0;
const int DIFF_MEDIUM = 1;
const int DIFF_HARD   = 2;
const int DIFF_CUSTOM = 3;

const int EMPTY_EASY   = 40;
const int EMPTY_MEDIUM = 48;
const int EMPTY_HARD   = 55;
const int EMPTY_MIN    = 40;
const int EMPTY_MAX    = 64;

// ---------------------------------------------------------------------------
// 6. Start Screen layout — shared so that drawStartScreen (Mostafa),
//    drawTextInputBox and handleStartScreenInput (Omar) all use the SAME boxes.
//    Rectangle = { x, y, width, height }
// ---------------------------------------------------------------------------
const Rectangle START_CARD       = { 300,  40, 600, 700 };
const Rectangle START_NAME_BOX   = { 340, 362, 520,  44 }; // Omar draws the text box here
const Rectangle START_CUSTOM_BOX = { 340, 548, 520,  44 }; // Omar draws the text box here
const Rectangle START_BUTTON     = { 340, 668, 520,  52 };
// The 4 difficulty pills, index = DIFF_EASY .. DIFF_CUSTOM
const Rectangle START_DIFF_PILLS[4] = {
    { 340, 456, 121, 42 },
    { 473, 456, 121, 42 },
    { 606, 456, 121, 42 },
    { 739, 456, 121, 42 }
};

// ---------------------------------------------------------------------------
// 7. Which screen the game is showing
// ---------------------------------------------------------------------------
enum ScreenState { START, PLAYING, VICTORY, CONFIRM_EXIT };

// ---------------------------------------------------------------------------
// 8. Shared UI layout rectangles & helpers
// ---------------------------------------------------------------------------
const Rectangle BOARD_CARD = {
    (float)GRID_X - 44.0f,
    (float)GRID_Y - 40.0f,
    9.0f * CELL_SIZE + 60.0f,
    9.0f * CELL_SIZE + 84.0f
};

// Top Header Bar action buttons (drawn by Abdrahman, clicked via Omar's controller)
const Rectangle HEADER_NEW_GAME_BTN      = {  948.0f, 22.0f, 118.0f, 36.0f };
const Rectangle HEADER_EXIT_BTN          = { 1076.0f, 22.0f,  92.0f, 36.0f };

// Victory & Confirm-Exit Modal buttons
const Rectangle MODAL_VICTORY_PLAY_AGAIN = {  400.0f, 470.0f, 185.0f, 46.0f };
const Rectangle MODAL_VICTORY_EXIT       = {  615.0f, 470.0f, 185.0f, 46.0f };
const Rectangle MODAL_EXIT_CANCEL        = {  420.0f, 415.0f, 170.0f, 44.0f };
const Rectangle MODAL_EXIT_CONFIRM       = {  610.0f, 415.0f, 170.0f, 44.0f };

// Returns raylib's built-in font if a custom .ttf failed to load (texture.id == 0).
inline Font getSafeFont(Font font)
{
    return (font.texture.id == 0) ? GetFontDefault() : font;
}

// Draws text centered at (centerX, centerY).
inline void drawCenteredText(Font font, const char *text, float centerX, float centerY,
                             float fontSize, Color color)
{
    Vector2 size = MeasureTextEx(font, text, fontSize, TEXT_SPACING);
    DrawTextEx(font, text, { centerX - size.x / 2.0f, centerY - size.y / 2.0f },
               fontSize, TEXT_SPACING, color);
}

#endif
