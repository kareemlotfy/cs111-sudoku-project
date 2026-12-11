#include "win_and_input.h"
#include "board_utils.h"
#include "rules_and_hints.h"

/*
 * File: src/core/win_and_input.cpp
 * Owner: Omar Mohamed
 * Layer: Core Engine — Win Check & Input Validation Implementations (NO raylib, NO cin/cout)
 *
 * Dependencies Included:
 *   - "win_and_input.h"
 *   - "board_utils.h"     (Abdrahman)
 *   - "rules_and_hints.h" (Kareem)
 *
 * Dependency Functions Called:
 *   - From board_utils.h:
 *       * countEmptyCells(board)
 *   - From rules_and_hints.h:
 *       * isValidPlacement(board, row, col, val, conflictMsg)
 *
 * Functions to Implement Here:
 *   - isBoardCompleteAndValid (calls countEmptyCells & isValidPlacement)
 *   - validatePlayerName
 *   - parseAndValidateInt
 */