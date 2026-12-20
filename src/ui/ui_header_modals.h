#ifndef UI_HEADER_MODALS_H
#define UI_HEADER_MODALS_H

#include "raylib.h"
#include "ui_theme.h"
#include <string>

/*
 * File: src/ui/ui_header_modals.h
 * Owner: Abdrahman Abukhalil
 * Layer: Phase 2 raylib UI — Top Stats Header Bar & Victory/Exit Modals
 *
 * Dependencies Included:
 *   - "raylib.h"
 *   - "ui_theme.h"
 *   - <string>
 *
 * Functions to Declare Here:
 *   1. drawTopHeaderBar(playerName, emptyLeft, moveCount, hintCount, font by value) -> void
 *   2. drawVictoryAndExitModals(screenState, playerName, moveCount, hintCount, font by value) -> void
 */

// Shared modal button rectangles so drawing and click-handling stay aligned.
const Rectangle MODAL_VICTORY_PLAY_AGAIN = { 400, 470, 185, 46 };
const Rectangle MODAL_VICTORY_EXIT       = { 615, 470, 185, 46 };
const Rectangle MODAL_EXIT_CANCEL        = { 420, 415, 170, 44 };
const Rectangle MODAL_EXIT_CONFIRM       = { 610, 415, 170, 44 };

void drawTopHeaderBar(std::string playerName, int emptyLeft, int moveCount, int hintCount, int stepCount, Font font);
void drawVictoryAndExitModals(ScreenState screenState, std::string playerName, int moveCount, int hintCount, int stepCount, Font font);

#endif