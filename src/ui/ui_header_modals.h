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
 * Functions Declared Here (matching PRD Section 8 contracts):
 *   1. drawTopHeaderBar(playerName, emptyLeft, moveCount, hintCount, font by value) -> void
 *   2. drawVictoryAndExitModals(screenState, playerName, moveCount, hintCount, font by value) -> void
 */

void drawTopHeaderBar(std::string playerName, int emptyLeft, int moveCount, int hintCount, Font font);
void drawVictoryAndExitModals(ScreenState screenState, std::string playerName, int moveCount, int hintCount, Font font);

#endif
