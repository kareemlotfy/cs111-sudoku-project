#include "rules_and_hints.h"
#include "cell_helpers.h"

/*
 * File: src/core/rules_and_hints.cpp
 * Owner: Kareem Mohammed
 * Layer: Core Engine — Rules, Moves, Erase & Hint Implementations (NO raylib, NO cin/cout)
 *
 * Dependencies Included:
 *   - "rules_and_hints.h"
 *   - "cell_helpers.h" (Mostafa)
 *
 * Dependency Functions Called:
 *   - From cell_helpers.h:
 *       * isValidCoordAndValue(row, col, val)
 *       * isCellEditable(isGiven, row, col)
 *
 * Functions to Implement Here:
 *   - isValidPlacement (must ignore cell (row, col) itself when modifying an existing player entry!)
 *   - applyPlayerMove (calls isCellEditable, isValidPlacement)
 *   - erasePlayerCell (calls isCellEditable)
 *   - provideHint (calls isValidPlacement if checking candidate safety)
 */