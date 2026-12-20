#include "ui_header_modals.h"
#include "ui_layout.h"

/*
 * File: src/ui/ui_header_modals.cpp
 * Owner: Abdrahman Abukhalil
 * Layer: Phase 2 raylib UI — Implementations
 *
 * Dependencies Included:
 *   - "ui_header_modals.h"
 *   - "ui_layout.h" (Mostafa)
 *
 * Dependency Functions Called:
 *   - From ui_layout.h (Mostafa):
 *       * drawRoundedButton(bounds, label, isHovered, isPrimary, font)
 *   - From raylib.h:
 *       * DrawRectangle, DrawRectangleRounded, DrawRectangleRoundedLinesEx,
 *         DrawTextEx, MeasureTextEx, ColorAlpha, GetMousePosition,
 *         CheckCollisionPointRec, GetFontDefault
 *
 * Functions Implemented Here:
 *   - drawTopHeaderBar, drawVictoryAndExitModals
 */

// ===========================================================================
// 1. drawTopHeaderBar — top bar showing title, player name, and live stats.
// ===========================================================================
void drawTopHeaderBar(std::string playerName, int emptyLeft, int moveCount, int hintCount, int stepCount, Font font)
{
    font = getSafeFont(font);

    Rectangle bar = { 16.0f, 14.0f, (float)SCREEN_WIDTH - 32.0f, 52.0f };
    DrawRectangleRounded(bar, 0.22f, 12, COLOR_CARD);
    DrawRectangleRoundedLinesEx(bar, 0.22f, 12, 1.5f, COLOR_CARD_BORDER);

    // Left: App title + active player name
    std::string leftText = "Sudoku   |   Player: " + playerName;
    Vector2 leftSize = MeasureTextEx(font, leftText.c_str(), FONT_SIZE_HEADING, TEXT_SPACING);
    DrawTextEx(font, leftText.c_str(),
               { bar.x + 20.0f, bar.y + (bar.height - leftSize.y) / 2.0f },
               FONT_SIZE_HEADING, TEXT_SPACING, COLOR_TEXT);

    // Right: Live stats labels (Empty, Moves, Hints, Solver Steps)
    std::string statsText = "Empty: " + std::to_string(emptyLeft) +
                            "   |   Moves: " + std::to_string(moveCount) +
                            "   |   Hints: " + std::to_string(hintCount) +
                            "   |   Steps: " + std::to_string(stepCount);
    Vector2 statsSize = MeasureTextEx(font, statsText.c_str(), FONT_SIZE_BODY, TEXT_SPACING);
    DrawTextEx(font, statsText.c_str(),
               { bar.x + bar.width - statsSize.x - 20.0f, bar.y + (bar.height - statsSize.y) / 2.0f },
               FONT_SIZE_BODY, TEXT_SPACING, COLOR_PRIMARY);
}

// ===========================================================================
// 2. drawVictoryAndExitModals — overlays for VICTORY and CONFIRM_EXIT states.
// ===========================================================================
void drawVictoryAndExitModals(ScreenState screenState, std::string playerName,
                              int moveCount, int hintCount, int stepCount, Font font)
{
    if (screenState != VICTORY && screenState != CONFIRM_EXIT)
    {
        return;
    }

    font = getSafeFont(font);
    Vector2 mouse = GetMousePosition();

    // Dim the entire screen behind the modal so focus stays on the dialog.
    DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, ColorAlpha(BLACK, 0.45f));

    if (screenState == VICTORY)
    {
        Rectangle card = { 360.0f, 220.0f, 480.0f, 330.0f };
        DrawRectangleRounded(card, 0.06f, 12, COLOR_CARD);
        DrawRectangleRoundedLinesEx(card, 0.06f, 12, 2.0f, COLOR_CARD_BORDER);

        float cx = card.x + card.width / 2.0f;
        drawCenteredText(font, "Puzzle Solved!", cx, card.y + 56.0f, FONT_SIZE_TITLE, COLOR_HINT);
        std::string greeting = "Well done, " + playerName + "!";
        drawCenteredText(font, greeting.c_str(), cx, card.y + 114.0f, FONT_SIZE_HEADING, COLOR_TEXT);

        std::string summary = "Moves: " + std::to_string(moveCount) +
                              "   |   Hints: " + std::to_string(hintCount) +
                              "   |   Steps: " + std::to_string(stepCount);
        drawCenteredText(font, summary.c_str(), cx, card.y + 170.0f, FONT_SIZE_BODY, COLOR_TEXT_MUTED);

        bool hoverPlay = CheckCollisionPointRec(mouse, MODAL_VICTORY_PLAY_AGAIN);
        bool hoverExit = CheckCollisionPointRec(mouse, MODAL_VICTORY_EXIT);
        drawRoundedButton(MODAL_VICTORY_PLAY_AGAIN, "Play Again", hoverPlay, true, font);
        drawRoundedButton(MODAL_VICTORY_EXIT, "Exit", hoverExit, false, font);
    }
    else if (screenState == CONFIRM_EXIT)
    {
        Rectangle card = { 390.0f, 250.0f, 420.0f, 245.0f };
        DrawRectangleRounded(card, 0.06f, 12, COLOR_CARD);
        DrawRectangleRoundedLinesEx(card, 0.06f, 12, 2.0f, COLOR_CARD_BORDER);

        float cx = card.x + card.width / 2.0f;
        drawCenteredText(font, "Exit Game?", cx, card.y + 55.0f, FONT_SIZE_HEADING, COLOR_TEXT);
        drawCenteredText(font, "Your current puzzle progress will be lost.",
                         cx, card.y + 105.0f, FONT_SIZE_SMALL, COLOR_TEXT_MUTED);

        bool hoverCancel = CheckCollisionPointRec(mouse, MODAL_EXIT_CANCEL);
        bool hoverConfirm = CheckCollisionPointRec(mouse, MODAL_EXIT_CONFIRM);
        drawRoundedButton(MODAL_EXIT_CANCEL, "Cancel", hoverCancel, false, font);
        drawRoundedButton(MODAL_EXIT_CONFIRM, "Exit", hoverConfirm, true, font);
    }
}
