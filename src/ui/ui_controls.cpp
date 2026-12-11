#include "ui_controls.h"
#include "ui_layout.h"
#include "../core/board_utils.h"
#include "../core/cell_helpers.h"
#include "../core/rules_and_hints.h"
#include "../core/win_and_input.h"
#include "../core/generator_solver.h"

/*
 * File: src/ui/ui_controls.cpp
 * Owner: Omar Mohamed
 * Layer: Phase 2 raylib UI — Implementations
 *
 * Dependencies Included:
 *   - "ui_controls.h"
 *   - "ui_layout.h"                (Mostafa)
 *   - "../core/board_utils.h"      (Abdrahman)
 *   - "../core/cell_helpers.h"     (Mostafa)
 *   - "../core/rules_and_hints.h"  (Kareem)
 *   - "../core/win_and_input.h"    (Omar)
 *   - "../core/generator_solver.h" (Ahmed)
 *
 * Dependency Functions Called:
 *   - From ui_layout.h (Mostafa):
 *       * drawRoundedButton(...)
 *   - From core/board_utils.h (Abdrahman):
 *       * initializeBoard(...), countEmptyCells(...), isEmptyCountInRange(...)
 *   - From core/cell_helpers.h (Mostafa):
 *       * isValidCoordAndValue(...), isCellEditable(...), resetGameStats(...)
 *   - From core/rules_and_hints.h (Kareem):
 *       * applyPlayerMove(...), erasePlayerCell(...), provideHint(...)
 *   - From core/win_and_input.h (Omar):
 *       * isBoardCompleteAndValid(...), validatePlayerName(...), parseAndValidateInt(...)
 *   - From core/generator_solver.h (Ahmed):
 *       * generateCompleteBoard(...), createPuzzle(...), applyLogicalStep(...)
 *   - From raylib.h:
 *       * GetMousePosition, CheckCollisionPointRec, IsMouseButtonPressed,
 *         IsKeyPressed, GetCharPressed, GetFrameTime, SetMouseCursor,
 *         DrawRectangleRounded, DrawRectangleRoundedLinesEx, DrawTextEx
 *
 * Functions to Implement Here:
 *   - drawTextInputBox, drawNumberPadAndActions, handleStartScreenInput, handleGameInput
 */