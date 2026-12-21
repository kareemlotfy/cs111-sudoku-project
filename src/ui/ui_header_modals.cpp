#include "ui_header_modals.h"
#include "ui_layout.h"

/*
 * File: src/ui/ui_header_modals.cpp
 * Owner: Abdrahman Abukhalil
 * Layer: Phase 2 raylib UI — Implementations
 *
 * Dependencies Included:
 *   - "ui_header_modals.h"
 *   - "ui_layout.h" (Mostafa — drawRoundedButton)
 *
 * Functions Implemented Here:
 *   - drawTopHeaderBar
 *   - drawVictoryAndExitModals
 */

// ===========================================================================
// 1. drawTopHeaderBar — Title, Player Name, Live Stats, New Game & Exit (PRD FR-8 / BR-1)
// ===========================================================================
void drawTopHeaderBar(std::string playerName, int emptyLeft, int moveCount, int hintCount, Font font)
{
    font = getSafeFont(font);
    Vector2 mouse = GetMousePosition();

    Rectangle bar = { 16.0f, 14.0f, (float)SCREEN_WIDTH - 32.0f, 52.0f };
    DrawRectangleRounded(bar, 0.22f, 12, COLOR_CARD);
    DrawRectangleRoundedLinesEx(bar, 0.22f, 12, 1.5f, COLOR_CARD_BORDER);

    // Left: App title + active player name
    std::string leftText = "Sudoku   |   Player: " + playerName;
    Vector2 leftSize = MeasureTextEx(font, leftText.c_str(), FONT_SIZE_HEADING, TEXT_SPACING);
    DrawTextEx(font, leftText.c_str(),
               { bar.x + 20.0f, bar.y + (bar.height - leftSize.y) / 2.0f },
               FONT_SIZE_HEADING, TEXT_SPACING, COLOR_TEXT);

    // Center-right: Live stats (Empty, Moves, Hints)
    std::string statsText = "Empty: " + std::to_string(emptyLeft) +
                            "   |   Moves: " + std::to_string(moveCount) +
                            "   |   Hints: " + std::to_string(hintCount);
    Vector2 statsSize = MeasureTextEx(font, statsText.c_str(), FONT_SIZE_BODY, TEXT_SPACING);
    DrawTextEx(font, statsText.c_str(),
               { HEADER_NEW_GAME_BTN.x - statsSize.x - 24.0f, bar.y + (bar.height - statsSize.y) / 2.0f },
               FONT_SIZE_BODY, TEXT_SPACING, COLOR_PRIMARY);

    // Right: Header New Game & Exit buttons (reusing Mostafa's drawRoundedButton)
    bool hoverNew = CheckCollisionPointRec(mouse, HEADER_NEW_GAME_BTN);
    bool hoverExit = CheckCollisionPointRec(mouse, HEADER_EXIT_BTN);
    drawRoundedButton(HEADER_NEW_GAME_BTN, "New Game", hoverNew, false, font);
    drawRoundedButton(HEADER_EXIT_BTN, "Exit", hoverExit, false, font);
}

// ===========================================================================
// 2. drawVictoryAndExitModals — overlays for VICTORY and CONFIRM_EXIT states.
// ===========================================================================
void drawVictoryAndExitModals(ScreenState screenState, std::string playerName,
                              int moveCount, int hintCount, Font font)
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
                              "   |   Hints: " + std::to_string(hintCount);
        drawCenteredText(font, summary.c_str(), cx, card.y + 170.0f, FONT_SIZE_BODY, COLOR_TEXT_MUTED);

        bool hoverPlay = CheckCollisionPointRec(mouse, MODAL_VICTORY_PLAY_AGAIN);
        bool hoverExit = CheckCollisionPointRec(mouse, MODAL_VICTORY_EXIT);
        drawRoundedButton(MODAL_VICTORY_PLAY_AGAIN, "New Game", hoverPlay, true, font);
        drawRoundedButton(MODAL_VICTORY_EXIT, "Exit", hoverExit, false, font);
    }
    else if (screenState == CONFIRM_EXIT)
    {
        Rectangle card = { 390.0f, 250.0f, 420.0f, 245.0f };
        DrawRectangleRounded(card, 0.06f, 12, COLOR_CARD);
        DrawRectangleRoundedLinesEx(card, 0.06f, 12, 2.0f, COLOR_CARD_BORDER);

        float cx = card.x + card.width / 2.0f;
        drawCenteredText(font, "Are you sure you want to exit?", cx, card.y + 58.0f, FONT_SIZE_HEADING, COLOR_TEXT);
        drawCenteredText(font, "Your current puzzle progress will be lost.",
                         cx, card.y + 106.0f, FONT_SIZE_SMALL, COLOR_TEXT_MUTED);

        bool hoverCancel = CheckCollisionPointRec(mouse, MODAL_EXIT_CANCEL);
        bool hoverConfirm = CheckCollisionPointRec(mouse, MODAL_EXIT_CONFIRM);
        drawRoundedButton(MODAL_EXIT_CANCEL, "No, Keep Playing", hoverCancel, false, font);
        drawRoundedButton(MODAL_EXIT_CONFIRM, "Yes, Exit", hoverConfirm, true, font);
    }
}
