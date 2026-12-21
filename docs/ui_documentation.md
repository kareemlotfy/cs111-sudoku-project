# Sudoku (`raylib` Edition) — UI Layer Documentation

This document explains every file and function in `src/ui/` and how they are wired together in [`src/main.cpp`](../src/main.cpp).

---

## Window Layout Overview (`1200 × 780`)

| Region | Position & Size | Owner / Module |
| :--- | :--- | :--- |
| **Start Screen Card** | `{300, 40, 600, 700}` | `ui_layout` + `ui_controls` |
| **Top Header Bar** | `{16, 14, 1168, 52}` | `ui_header_modals` |
| **9×9 Board Card & Grid** | Origin `(60, 120)`, `CELL_SIZE = 64` (`576 × 576`) | `ui_board_cells` + `ui_layout` |
| **Feedback Toast** | `{672, 80, 512, 44}` | `ui_board_cells` |
| **Number Pad & Actions** | `{672, 138, 512, 260}` | `ui_controls` |
| **Solver Log Panel** | `{672, 412, 512, 328}` | `ui_app_solver` |
| **Victory / Exit Modals** | Centered overlay (`1200 × 780` dimmed) | `ui_header_modals` |

---

## 1. [`src/ui/ui_theme.h`](../src/ui/ui_theme.h)
Defines all shared constants (`const`, `#define`, `enum`) so every UI module uses identical geometry, colors, and typography:
- **Window & Grid:** `SCREEN_WIDTH` (`1200`), `SCREEN_HEIGHT` (`780`), `GRID_X` (`60`), `GRID_Y` (`120`), `CELL_SIZE` (`64`).
- **Palette:** `COLOR_BACKGROUND`, `COLOR_CARD`, `COLOR_CARD_BORDER`, `COLOR_TEXT`, `COLOR_TEXT_MUTED`, `COLOR_PRIMARY`, `COLOR_GIVEN_TEXT`, `COLOR_PLAYER_TEXT`, `COLOR_HINT`, `COLOR_ERROR`, `COLOR_ERROR_BG`.
- **Difficulty Presets:** `DIFF_EASY` (`40`), `DIFF_MEDIUM` (`48`), `DIFF_HARD` (`55`), `DIFF_CUSTOM` (`40..64`).
- **Start Screen Rectangles:** `START_CARD`, `START_NAME_BOX`, `START_CUSTOM_BOX`, `START_BUTTON`, `START_DIFF_PILLS[4]`.
- **Screen State:** `enum ScreenState { START, PLAYING, VICTORY, CONFIRM_EXIT }`.

---

## 2. [`src/ui/ui_app_solver.cpp`](../src/ui/ui_app_solver.cpp) — App Shell & Solver Log

### `initAppWindow(width, height, title, fontPath, outFont)`
- **Purpose:** Initializes the `raylib` window with 4× MSAA anti-aliasing, sets the frame rate to `60 FPS`, and disables the default `ESC`-to-close behavior (`SetExitKey(KEY_NULL)`) so `ESC` can trigger the confirmation modal.
- **Font Loading:** Loads `fontPath` via `LoadFontEx`; if not found, falls back to `C:/Windows/Fonts/segoeui.ttf` or `GetFontDefault()`. Applies `TEXTURE_FILTER_BILINEAR` for crisp text scaling.

### `shutdownAppWindow(font)`
- **Purpose:** Safely unloads the custom `Font` (skipping raylib's built-in default font) and closes the window via `CloseWindow()`.

### `drawSolverLogPanel(panelBounds, solverLog, scrollOffset, font)`
- **Purpose:** Renders the scrollable **Step-by-Step Solver Log** card.
- **Behavior:**
  - Draws the card header and divider line.
  - Tracks mouse-wheel movement (`GetMouseWheelMove()`) when the cursor is over `panelBounds` and clamps `scrollOffset` within `[0, maxScroll]`.
  - Uses `BeginScissorMode` / `EndScissorMode` to clip log entries cleanly inside the viewport, alternating subtle row shading for readability.

---

## 3. [`src/ui/ui_layout.cpp`](../src/ui/ui_layout.cpp) — Buttons, Start Screen & Grid

### `drawRoundedButton(bounds, label, isHovered, isPrimary, font)`
- **Purpose:** Reusable pill-shaped button shared across all UI modules.
- **Behavior:** Uses filled `COLOR_PRIMARY` when `isPrimary` is `true` or white `COLOR_CARD` with a border when `false`, applies a hover tint via `ColorBrightness`, and centers `label`.

### `drawStartScreen(playerName, customText, selectedDiff, errMsg, font)`
- **Purpose:** Draws the Start Screen card, title, 5-line rules list, field labels, 4 difficulty pill buttons, custom count summary, optional error banner, and the **Start Game** button.

### `drawBoardGridAndLabels(gridX, gridY, cellSize, font)`
- **Purpose:** Draws the outer board card border, thin `1 px` cell lines, bold `3 px` lines around every 3×3 box, `1–9` row/column labels, and the color legend beneath the board.
- **Note:** Must be called *after* `drawBoardHighlightsAndCells` so grid lines render on top of cell highlights.

---

## 4. [`src/ui/ui_board_cells.cpp`](../src/ui/ui_board_cells.cpp) — Cell Highlights & Toast

### `drawBoardHighlightsAndCells(board, isGiven, selectedRow, selectedCol, errorRow, errorCol, hintRow, hintCol, font)`
- **Purpose:** Renders cell background highlights, digits, and selection/error borders for all 81 cells.
- **Highlight Priority:**
  1. Error flash (`RED` tint + border)
  2. Hint / Solver step flash (`GREEN` tint)
  3. Selected cell (`SKYBLUE` tint + `BLUE` border)
  4. Same-digit highlight (all cells matching the selected cell's digit)
  5. Crosshair highlight (same row, column, or 3×3 box)
- **Digit Colors:** Dark slate for given clues (`isGiven == true`), blue for player entries, green for hints, red for conflicts.

### `drawFeedbackToast(bounds, feedbackMsg, isError, font)`
- **Purpose:** Draws a rounded status banner above the number pad showing the latest move, hint, or conflict message in green (success) or red (error).

---

## 5. [`src/ui/ui_controls.cpp`](../src/ui/ui_controls.cpp) — Inputs, Number Pad & Controller

### `drawTextInputBox(bounds, text, placeholder, isFocused, font)`
- **Purpose:** Draws a rounded text input field with a placeholder when empty, primary blue border when focused, and a blinking vertical caret.

### `drawNumberPadAndActions(panelOrigin, mousePos, font)`
- **Purpose:** Draws the right-hand controls card containing a 3×3 digit pad (`1–9`) and the 4 PRD action buttons: **Erase**, **Hint**, **Next Logical Step**, and **Auto-Solve Steps**.

### `handleStartScreenInput(playerName, customText, selectedDiff, activeField, emptyTarget, screenState, errMsg)`
- **Purpose:** Processes mouse clicks on the text boxes and difficulty pills, `Tab` focus switching, character typing/backspace, and **Start Game** / `Enter` submission.
- **Validation:** Calls `validatePlayerName` and `parseAndValidateInt` (`40–64`). Returns `true` and switches `screenState` to `PLAYING` when valid.

### `handleGameInput(...)`
- **Purpose:** Central event controller during `PLAYING`, `VICTORY`, and `CONFIRM_EXIT` states.
- **Behavior:**
  - Handles modal buttons (`Play Again`, `Cancel`, `Exit`) and `ESC` toggle.
  - Runs the `Auto-Solve` timer (`0.10 s` per logical step) when active.
  - Maps board clicks and arrow keys to `(selectedRow, selectedCol)`.
  - Routes `1–9` (keyboard or pad) to `applyPlayerMove`, `Backspace`/`Delete`/`0`/`Erase` to `erasePlayerCell`, `Hint` to `provideHint`, and `Next Step` to `applyLogicalStep`.
  - Checks `isBoardCompleteAndValid(board)` after updates and transitions to `VICTORY` when solved.

---

## 6. [`src/ui/ui_header_modals.cpp`](../src/ui/ui_header_modals.cpp) — Header Bar & Modals

### `drawTopHeaderBar(playerName, emptyLeft, moveCount, hintCount, font)`
- **Purpose:** Renders the top header bar displaying the app title and active player's name on the left, live `Empty`, `Moves`, and `Hints` counters in the center-right, and **New Game** and **Exit** buttons on the right.

### `drawVictoryAndExitModals(screenState, playerName, moveCount, hintCount, font)`
- **Purpose:** Renders a dimmed full-screen overlay and centered dialog card for:
  - **`VICTORY`**: Displays `"Puzzle Solved!"`, player name, final moves/hints, and **Play Again** / **Exit** buttons.
  - **`CONFIRM_EXIT`**: Displays `"Exit Game?"` warning and **Cancel** / **Exit** buttons.
