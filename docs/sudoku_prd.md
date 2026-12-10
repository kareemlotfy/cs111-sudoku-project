# Product Requirements Document (PRD): Sudoku â€” Modern 2026 `raylib` Edition (C-CS111 Project 6)

## 1. Document Overview & Project Metadata

| Field | Details |
| :--- | :--- |
| **Course** | C-CS111: Introduction to Computing & Programming (Fall 2026) |
| **Institution** | Egypt University of Informatics â€” Faculty of Computing & Information Sciences |
| **Project** | Project [6] â€” Sudoku |
| **Support TA** | Eng. Mohamed Salah |
| **Submission Deadline** | **24 December 2026** (14 days from 10 December 2026) |
| **Implementation Stack** | Pure C++ Core Logic (Console-First MVP) â†’ **`raylib`** Modern 2026 Desktop GUI *(pending TA approval)* |
| **Team Members (5)** | Ahmed Ismail, Kareem Mohammed, Omar Mohamed, Mostafa Al Zarka, Abdrahman Abukhalil |

### 1.1 Product Vision
Build a sleek, crash-free C++ desktop 9Ã—9 Sudoku application styled after modern 2026 puzzle apps (clean sans-serif typography, rounded cards, crosshair & same-number cell highlighting, subtle animations, and a live Step-by-Step Logical Solver side panel) powered by **`raylib`** and backed by a strictly modular, global-free CS111 C++ game engine.

### 1.2 Hard Constraints & Penalty-Avoidance Rules
> [!CAUTION]
> Violating any of the following rules triggers severe rubric penalties. Every team member must follow them strictly.

1. **TA Approval Required (`-5 pts` if skipped):** Get written approval from Eng. Mohamed Salah for **`raylib`** and any C++ header/feature not yet covered in class before writing feature code.
2. **Course Compiler Compatibility (`0/55` on Components A & B if it fails to compile):** Confirm with the TA which compiler/IDE is used and verify clean compilation with zero errors.
3. **Zero Global Variables:** All game state (`board`, `solution`, `isGiven`, UI state, stats) must be declared locally (in `main()`) and passed explicitly via function parameters (by value or by reference).
4. **Zero Runtime Crashes (`-3 pts` per crash, up to `-9 pts`):** Guard all array indices (`0..8`), mouse coordinate conversions, font loading fallbacks, and text inputs.
5. **Individual Ownership (Component G + Aâ€“C penalty risk):** Every memberâ€”including both sâ€”must write, explain, and be able to modify their own C++ functions live (including justifying pass-by-value vs. pass-by-reference).
6. **Demo Video Cap (`-2 pts` + cut-off if > 5 min; `0` if inaccessible):** Strictly under 5 minutes, uploaded to Google Drive with public "Anyone with the link can view" permissions, linked in both the Report and `README.txt`.

---

## 2. Required TA Approvals Checklist (Send to Eng. Mohamed Salah ASAP)

> [!IMPORTANT]
> Switching to `raylib` cuts your TA approval list down to **4 clean, low-risk items** (no FreeType, no SDL2/GLFW, no heavy OOP!). Confirm these with Eng. Mohamed Salah immediately (**10â€“11 Dec**).

| # | Approval Item | Why It Needs TA Sign-Off | What to Ask / Confirm with the TA |
| :---: | :--- | :--- | :--- |
| **1** | **`raylib` Library (GUI Bonus)** | Self-contained, procedural C/C++ graphics library not covered in lectures (zero external dependencies). | *"Can we use `raylib` to build the GUI bonus (+5 pts) for Project 6 (Sudoku)? It is self-contained and procedural, so our whole codebase stays function-based with zero global variables."* |
| **2** | **Standard Headers / Minor Features Not Yet Covered** | Depending on what lectures have covered by Dec 6: `<random>` / `<ctime>` (for board randomization), `<string>`, `<vector>` (for the Step-by-Step Solver log), or `struct` (optional, for grouping UI theme/button rectangles). | *"Are `<random>`, `<vector>`, and `struct` (for grouping UI coordinates/colors) approved, or should we stick strictly to fixed-size arrays?"* |
| **3** | **Multi-File Project & Submission Packaging** | Guidelines mention submitting a `.cpp` file, whereas a `raylib` GUI app includes a `.ttf` font file and build/project settings (e.g., `.cpp`/`.h` + font `.ttf` + Visual Studio/Code::Blocks/MinGW build script). | *"Can our submission zip include our `.cpp`/`.h` files, `.ttf` font asset, and build instructions in `README.txt` (plus a prebuilt `.exe` if helpful), and which exact compiler/IDE will be used during testing?"* |
| **4** | **Component B (Input Validation) in a GUI** | Rubric Section B mentions `cin.clear()`/`cin.ignore()` (written for CLI apps). | *"In our `raylib` GUI, we will validate the Player Name input box, custom empty-cell count box (`40â€“81`), and cell keyboard/keypad inputsâ€”rejecting letters, symbols, negatives, and out-of-range values with clear on-screen error banners. Will this satisfy full marks for Component B?"* |

> [!TIP]
> **Console-First + Go / No-Go Safety Gate (14 December):** Build the complete, `cin`/`cout`-free **Core Engine + Console MVP first (Dec 10â€“14)** so you have a 100% submittable game with 10 days to spare. By **14 Dec**, confirm `raylib` compiles with a `.ttf` font; if the TA declines `raylib`, add **Colored CLI (+2)** on top of your working Console MVP for zero schedule loss!

---

## 3. Grading Alignment & Bonus Strategy

### 3.1 Score Breakdown (100 Points + Up to +5 Bonus, Capped at 100)

| Component | Max Pts | Primary Focus | Key Success Criteria |
| :--- | :---: | :--- | :--- |
| **A. Functional Completeness** | 40 | Core Engine + GUI | All 9 Project 6 checklist items work smoothly during demo & TA test run. |
| **B. Robustness & Input Validation** | 15 | Input & Event Guards | Every text box, custom count, cell edit, and button rejects invalid inputs cleanly with clear messages; zero crashes. |
| **C. Code Quality & Use of Functions** | 15 | Pure Procedural C++ | Single-purpose functions, zero globals, proper pass-by-value/ref, DRY logic, header comments. |
| **D. User Interface & Experience** | 10 | 2026 Modern `raylib` UI | Crisp 9Ã—9 grid with 3Ã—3 borders, row/col labels, crosshair & matching-digit highlights, smooth flow. |
| **E. Report (5+ pages)** | 10 | Documentation & QA | Algorithm theory in own words, complete function/workload table, â‰¥10 test cases, sample GUI screenshots, challenges, refs. |
| **F. README & Demo Video** | 5 | Manual & Video | Clear build/run steps + controls in `README.txt`; â‰¤5-minute accessible Drive video covering all features + invalid input + win. |
| **G. Individual Discussion** | 5 | Every Member | Every member explains their own C++ functions, modifies them on request, and justifies pass-by-value vs. pass-by-reference. |
| **Bonus (Max +5 total)** | +5 | GUI + Hint + Solver | Counted only if Component A â‰¥ 30/40. Final grade capped at 100. |

### 3.2 Bonus Plan (13 Points of Coverage Against the +5 Cap)

| Bonus Item | Rubric Max | Planned? | Rationale |
| :--- | :---: | :---: | :--- |
| **GUI (`raylib`)** | +5 pts | **Yes (Primary)** | Modern 2026 visual polish + procedural C++ simplicity; alone reaches the full +5 cap *(pending TA approval)*. |
| **Hint Option** | +3 pts | **Yes** | Clean "Hint" button in the side panel; strong safety net for bonus points. |
| **Step-by-Step Logical Solver (Challenge)** | +5 pts | **Yes** | Showcases the CP member's algorithmic strength with live animated deductions and explanations in a side card. |
| **Colored CLI** | +2 pts | **Fallback Only** | Cannot be stacked with GUI; kept as fallback only if GUI is not approved. |

---

## 4. Functional Requirements (Mandatory â€” 40 Points)

### FR-1: Welcome Screen, Player Name & Instructions *(2 pts)*
- Launch into a modern **Start Screen** displaying:
  - Game title and concise Sudoku rules & controls (click a cell, type `1â€“9` or use the on-screen number pad, erase, Hint, Step-by-Step Solver).
  - A **Player Name** text input box (rejects blank/whitespace-only names with an inline red error message).
  - Difficulty / Empty-Cell selector: presets inside `[40, 81]` (**Easy: 40**, **Medium: 48**, **Hard: 55**) plus a **Custom** numeric text box strictly validated within `40â€“81`.
  - A prominent **Start Game** button.
- During gameplay, display the player's name and live stats (remaining empty cells, moves, hints used) persistently in the top header bar.

### FR-2: Random Valid Complete 9Ã—9 Solution Generation *(8 pts)*
- Dynamically generate a fresh, randomized, complete, valid 9Ã—9 Sudoku solution at the start of every new game (never hardcoded).
- Every row, column, and 3Ã—3 subgrid contains digits `1â€“9` exactly once.
- Properly seed the random generator so every new game produces a distinct board.
- Keep the complete solution in a separate read-only `solution[9][9]` array (used for carving and Hints, never revealed during normal play).

### FR-3: Puzzle Creation by Cell Removal *(4 pts)*
- Copy `solution[9][9]` into `board[9][9]` and randomly remove cells so the **empty cell count is strictly within `[40, 81]`**.
- Record all remaining clues in `isGiven[9][9]` (`true` = locked starting clue, `false` = player-editable cell).
- During carving for standard/challenge puzzles, verify the resulting puzzle remains **logically solvable without guessing** so the Step-by-Step Solver (BR-3) can solve it cleanly.

### FR-4: Board Display & Visual Clarity *(5 pts + 10 pts Component D)*
- Render a centered, crisp 9Ã—9 Sudoku board with:
  - Clear **row labels (`1â€“9`)** on the left and **column labels (`1â€“9`)** along the top.
  - Thin 1px inner cell dividers and bold 3px **3Ã—3 subgrid borders**.
  - Clear visual distinction between **Given (locked) clues**, **Player-entered numbers**, and **Empty cells**, plus a compact legend.

### FR-5: Gameplay Moves, Cell Modification & Given-Cell Protection *(4 pts)*
- Players select any cell via mouse click (or arrow keys) and enter a digit `1â€“9` via keyboard or the on-screen number pad.
- **Given-Cell Protection:** Attempting to modify or erase a cell where `isGiven[r][c] == true` leaves it unchanged and triggers a clear error toast (*"Cell (R, C) is a fixed clue and cannot be changed."*).
- **Modifying Player-Entered Values:** Players can overwrite or erase any non-given cell at any time.
  - *Critical Edge Case:* When overwriting an existing player cell `(r, c)`, rule validation **must ignore `(r, c)` itself** so it never flags a false self-conflict.
- Support an **Erase** button (`Backspace` / `Delete` / `0` key) to clear a player-entered cell back to empty.

### FR-6: Sudoku Rule Conflict Validation *(6 pts)*
- Before placing `1â€“9` at `(r, c)`, validate against:
  1. Row `r` (excluding `(r, c)`),
  2. Column `c` (excluding `(r, c)`),
  3. The 3Ã—3 box containing `(r, c)` (excluding `(r, c)`).
- On conflict, **reject the move**, leave the board unchanged, flash the cell border red briefly, and show a specific banner explaining *where* the conflict occurred (e.g., *"Invalid move: 7 already exists in Row 3 and Box 1."*).
- If locally valid, accept the moveâ€”even if it differs from the hidden `solution`â€”so the player can continue and revise it later.

### FR-7: Completion Detection & Victory State *(4 pts)*
- After every accepted placement, check whether all 81 cells are non-empty **and** pass a full-board validity check (every row, column, and 3Ã—3 box contains `1â€“9` uniquely).
- On completion, display a dimmed-backdrop **Victory Modal** showing the completed board behind it, congratulating the player by name, and summarizing moves made and hints used.

### FR-8: New Game / Exit Flow *(2 pts)*
- Provide **New Game** and **Exit** buttons on both the gameplay header and the Victory Modal.
- **New Game:** Resets all arrays (`board`, `solution`, `isGiven`), counters (`moveCount`, `hintCount`, `emptyCount`), and solver log cleanly.
- **Exit:** Opens an explicit **Exit Confirmation Modal** (*"Are you sure you want to exit? Yes / No"*) before terminating cleanly.

---

## 5. Bonus & Challenge Requirements (Modern 2026 `raylib` GUI + Hint + Solver)

### BR-1: Modern 2026 `raylib` Visual & UX Specification *(Bonus: +5 pts)*
To match the polish of modern 2026 Sudoku apps while keeping the code 100% procedural C++:
- **Typography:** Load a clean modern `.ttf` sans-serif font (e.g., *Inter*, *Plus Jakarta Sans*, or *Outfit*) with bilinear smoothing (`TEXTURE_FILTER_BILINEAR`) â€” never the default blocky font.
- **Color Palette (Clean Modern Light or Slate-Dark Theme â€” optional Light/Dark toggle button!):**
  - *Example Slate-Dark Palette:* Deep slate canvas (`#0F172A`), elevated rounded card surfaces (`#1E293B`), subtle grid lines (`#334155`), bold 3Ã—3 borders (`#94A3B8`), crisp white Given clues (`#F8FAFC`), vibrant sky-blue Player entries (`#38BDF8`), emerald Hint/Solver highlight (`#34D399`), soft coral Conflict flash (`#FB7185`).
- **Signature Modern Sudoku UX:**
  - **Crosshair Highlight:** Clicking cell `(r, c)` softly tints its entire row `r`, column `c`, and 3Ã—3 box.
  - **Same-Number Highlight:** Clicking a filled cell (e.g., containing `7`) softly highlights all other `7`s on the board.
  - **Micro-Feedback:** Smooth button hover tints, brief red border flash (~0.6s timer) on invalid moves, soft green highlight on Hint/Solver placements.
- **Screen Layout (e.g., 1200Ã—780 fixed/clean window):**
  - **Top Header Bar:** App logo/title, Player Name badge, Remaining Empty Cells, Moves, Hints, Theme toggle (optional), New Game, Exit.
  - **Left/Center Card:** 9Ã—9 Sudoku Board with `1â€“9` row/col labels, thick 3Ã—3 borders, and compact legend underneath.
  - **Right Side Panel:**
    - Rounded `3Ã—3` **Number Pad (`1â€“9`)** + **Erase** pill button.
    - Action buttons: **Hint**, **Next Logical Step**, **Auto-Solve Steps**.
    - **Status / Error Toast Card** (displays conflict reasons, hints, or input errors clearly).
    - **Step-by-Step Explanation Log Card** (shows the latest logical deduction steps cleanly).
  - **Custom Procedural Widgets (No retro gray `raygui` look!):** Build clean rounded buttons and text-input boxes as small, reusable `raylib` functions (`drawRoundedButton`, `drawTextInputBox`) so the UI looks modern *and* stays easy to explain in Component G.

### BR-2: Hint Option *(Bonus: +3 pts)*
- Clicking **Hint** checks the current board against `solution`:
  - If an earlier player-entered cell contradicts `solution` (blocking a valid completion), highlight that player cell and notify the player clearly (*"Your entry at Row R, Col C prevents a valid solutionâ€”try changing it first!"*).
  - Otherwise, pick an empty cell, highlight it in emerald green, place/suggest the guaranteed-correct digit, display `"Hint: Row R, Col C = V"` in the feedback card, and increment `hintCount`.

### BR-3: Step-by-Step Logical Solver with Explanations *(Challenge: +5 pts)*
- **Core Spec Rule:** Place **only values proven 100% logically certain**, **without removing any cell** (no backtracking/guessing in the solver output).
- **Logical Rules (in priority order):**
  1. **Hidden Single in a 3Ã—3 Box** *(matches both examples on Page 21 of the project PDF)*: Explain which rows/columns inside the box block all other empty cells for digit `d`.
  2. **Naked Single (Sole Candidate in a Cell):** Explain that all other digits `1â€“9` already appear in the cell's row, column, or 3Ã—3 box.
  3. **Hidden Single in a Row or Column:** Explain why only one empty cell in that row/column can hold digit `d`.
  4. **Stretch (CP Member):** *Pointing Pairs / Box-Line Reduction* to unlock further singles without guessing.
- **GUI Experience:**
  - **Next Logical Step** button: Deduces and places 1 cell, highlights it on the board, and appends the numbered explanation (`Step k: Row R, Col C = V â€” Reason: ...`) to the side panel log.
  - **Auto-Solve Steps** button: Automatically steps through at a readable pace (e.g., 1 step every 0.35s using `raylib` frame delta timeâ€”zero freezing!) so the TA can watch it solve live during the 5-minute demo.
  - If the player introduced a mistake prior to clicking Solve, notify them and offer to solve from the clean initial puzzle state.

---

## 6. Architecture & Robustness Strategy

### 6.1 Clean Two-Layer Procedural Architecture
1. **Core Game Engine (Pure Standard CS111 C++ â€” Zero `raylib` headers!):**
   - Plain single-responsibility functions operating on `int board[9][9]`, `int solution[9][9]`, and `bool isGiven[9][9]`.
   - **Zero global variables.** Strict pass-by-value for read-only scalars, pass-by-reference for modified outputs/counters, and `const` arrays for read-only inspection.
   - Independently unit-testable in the console before UI integration.
2. **`raylib` UI & Input Layer (Pure Procedural C++ Functions â€” Zero Forced OOP!):**
   - Clean drawing functions (`drawStartScreen`, `drawBoard`, `drawSidePanel`, `drawModals`) and input-handling functions (`handleStartScreenInput`, `handleGameInput`), all taking game/UI state via parameters.

### 6.2 GUI Input Validation (Securing All 15 Points of Component B)
- **Player Name Text Box:** Accepts printable name characters up to max length (e.g., 24 chars); rejects empty/whitespace-only submission with a clear inline error prompt.
- **Custom Empty-Cell Text Box:** Accepts typed characters and validates on submit (or live) that the string is purely digits (rejecting letters `abc`, symbols `@#$`, negatives `-5`, decimals `45.5`) and strictly within `[40, 81]`, displaying an explicit error message on failure.
- **Board Keyboard & Keypad Input:** Only digits `1â€“9` (plus `Backspace`/`Delete` to erase) are accepted; typing letters/symbols when a cell is selected shows a clear error toast (*"Invalid key: please enter a digit from 1 to 9."*). Attempting to type with no cell selected prompts the player to select a cell first.
- **Bounds & Window Safety:** Clamp/validate all mouse-to-grid `(row, col)` mappings to `0..8` before touching arrays; handle window close (`X`) cleanly via the Exit Confirmation Modal.

### 6.3 System Flow Diagram

```mermaid
flowchart TD
    A["Launch raylib Window & Load Modern Font"] --> B["Start Screen: Rules, Player Name & Difficulty (40-81)"]
    B --> C{"Valid Name & Empty Count (40-81)?"}
    C -- "No" --> D["Show Inline Red Validation Error"] --> B
    C -- "Yes" --> E["Core Engine: Generate Random 9x9 Solution"]
    E --> F["Core Engine: Carve Puzzle & Build Given Mask"]
    F --> G["Render Modern 9x9 Board + Crosshair + Side Panel"]
    G --> H{"Mouse / Keyboard Event"}
    H -- "Click Cell / Arrow Keys" --> I["Update Selected Cell + Highlight Row/Col/Box/Same Digit"] --> G
    H -- "Digit 1-9 (Key or Pad)" --> J["Validate Selection, Given-Cell Lock & Sudoku Rules"]
    J --> K{"Valid Move?"}
    K -- "No" --> L["Flash Red + Show Exact Conflict/Error Toast"] --> G
    K -- "Yes" --> M["Update Board & Move Count"] --> N{"Board Full & Valid?"}
    N -- "No" --> G
    N -- "Yes" --> O["Show Dimmed Victory Modal + Final Stats"]
    H -- "Erase Button / Backspace" --> P["Validate Non-Given & Clear Cell to 0"] --> G
    H -- "Hint Button" --> Q["Core Engine: Safe Hint or Mistake Alert"] --> G
    H -- "Next Step / Auto-Solve" --> R["Core Engine: Deduce Logical Step + Update Log"] --> N
    H -- "New Game" --> B
    H -- "Exit / Window X" --> S{"Exit Confirmation Modal (Yes/No)"}
    O --> T{"New Game or Exit?"}
    T -- "New Game" --> B
    T -- "Exit" --> S
    S -- "No" --> G
    S -- "Yes" --> U["Unload Font, Close raylib Window & Exit"]
```

---

## 7. Team Task Distribution â€” Balanced Core Engine + `raylib` UI Split (5 Members)

> [!NOTE]
> **Balanced Ownership Principle:** Every single teammate owns **both** pure C++ **Core Engine** functions **and** **`raylib` Design/UI** functions, scaled cleanly to their skill level . Core Engine functions still follow the Golden Rule (**zero `cin`/`cout`**, **zero blocking loops**) so Phase 1 runs as a Console MVP and Phase 2 drops `raylib` cleanly on top. See [raylib_guide.md](./raylib_guide.md) for the exact `raylib` API reference.

| Member | Skill Tier *(Confirm!)* | Core Engine Ownership (Phase 1 â€” Pure C++) | `raylib` Design / UI Ownership (Phase 2) | Key `raylib` APIs Used |
| :--- | :--- | :--- | :--- | :--- |
| **Ahmed Ismail** || **Hard Algorithms:** Random 9Ã—9 solution generator (`generateCompleteBoard`), logically-solvable puzzle carver `40â€“81` (`createPuzzle`), and **Challenge Step-by-Step Logical Solver (+5)** (`findNextLogicalStep`, `applyLogicalStep`). | **App Shell & Scrollable Solver Log UI:** `raylib` window/font lifecycle (`initAppWindow`, `shutdownAppWindow`) + modern scrollable **Step-by-Step Explanation Log Card** (`drawSolverLogPanel`) with clipping & mouse-wheel scroll + final integration/audit. | `InitWindow`, `SetConfigFlags`, `SetTargetFPS`, `SetExitKey`, `LoadFontEx`, `SetTextureFilter`, `BeginScissorMode`, `EndScissorMode`, `GetMouseWheelMove`, `UnloadFont`, `CloseWindow` |
| **Kareem Mohammed** |  | **Rules, Moves & Hint Logic:** Reusable row/col/3Ã—3 box conflict checker ignoring `(r, c)` on overwrite (`isValidPlacement`), move placement & erase with given-cell protection (`applyPlayerMove`, `erasePlayerCell`), and **Hint Engine (+3)** (`provideHint`). | **Dynamic Cell Highlights & Feedback UI:** Modern 2026 **Crosshair & Same-Number Highlighting** + Given/Player/Hint/Red-Conflict cell rendering (`drawBoardHighlightsAndCells`) and animated **Feedback/Error Toast Card** (`drawFeedbackToast`). | `DrawRectangle`, `DrawRectangleRounded`, `DrawRectangleLinesEx`, `DrawTextEx`, `MeasureTextEx`, `ColorAlpha` |
| **Omar Mohamed** |  | **Win Check & Input Validation:** Full-board completion & validity verifier (`isBoardCompleteAndValid`), strict input validators (`validatePlayerName`, `parseAndValidateInt`), plus Phase 1 thin Console MVP `main()` and Phase 2 event controller (`handleStartScreenInput`, `handleGameInput`). | **Interactive Input & Controls UI:** Modern focused **Text Input Box** with blinking cursor & inline error (`drawTextInputBox`) for Player Name & Custom `40â€“81` box, plus interactive **`3Ã—3` Number Pad & Action Buttons** (`drawNumberPadAndActions`) and non-blocking timers. | `WindowShouldClose`, `GetMousePosition`, `CheckCollisionPointRec`, `IsMouseButtonPressed`, `IsKeyPressed`, `GetCharPressed`, `GetFrameTime`, `SetMouseCursor`, `DrawRectangleRoundedLinesEx` |
| **Mostafa Al Zarka** |  | **Coordinate & Lock Helpers:** Clean, Core helpers â€” checking valid `1â€“9` coordinates/values (`isValidCoordAndValue`), checking whether a cell is editable vs. locked (`isCellEditable`), and resetting game counters (`resetGameStats`). | **Start Screen, Grid Structure & Reusable Buttons:** Reusable modern rounded pill button (`drawRoundedButton`), **Start Screen** welcome card/rules/difficulty pills (`drawStartScreen`), and **9Ã—9 Grid Borders, `1â€“9` Labels & Legend** (`drawBoardGridAndLabels`). | `ClearBackground`, `DrawRectangleRounded`, `DrawLine`, `DrawLineEx`, `DrawTextEx`, `MeasureTextEx`, `ColorBrightness` |
| **Abdrahman Abukhalil** |  | **2D-Array Board Utilities:** Clean, Core utilities â€” resetting `board` & `isGiven` (`initializeBoard`), copying 9Ã—9 grids (`copyBoard`), counting empty cells (`countEmptyCells`), and checking `40â€“81` range (`isEmptyCountInRange`). | **Header Bar, Modals & QA/Docs Lead:** Modern **Top Stats Header Bar** (`drawTopHeaderBar` â€” name, empty left, moves, hints, New/Exit) and dimmed-backdrop **Victory & Exit Confirmation Modals** (`drawVictoryAndExitModals`), PLUS 12 Test Cases, 5+ page Report, `README.txt`, and â‰¤5-min Demo Video. | `DrawRectangle`, `DrawRectangleRounded`, `DrawTextEx`, `MeasureTextEx`, `ColorAlpha` |

### Why This Balanced Split Maximizes Component E & Component G Scores
- **Equal Breadth, Fair Difficulty:** Every teammate writes **both** pure CS111 Core C++ functions (arrays, loops, pass-by-value/ref) **and** visible `raylib` UI functionsâ€”so nobody is stuck with only documentation or only non-visual code, while the hardest algorithms and complex UI interactions stay with the CP-advanced and  members.
- **Viva-Safe for s:** Mostafa and Abdrahman each own crystal-clear CS111 Core functions *and* straightforward, visual `raylib` drawing functions that are effortless to explain and modify live in the Individual Discussion.

---

## 8. Function Interface Contract Table (Ready for Report Section E)

| Function Name | Owner | Layer | Purpose | Parameters (Pass Mode) | Return Value |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `generateCompleteBoard` | Ahmed Ismail | Core C++ | Randomly generates a valid complete 9Ã—9 Sudoku solution | `solution[9][9]` (array/ref) | `bool` |
| `createPuzzle` | Ahmed Ismail | Core C++ | Removes `emptyTarget` (`40â€“81`) cells, builds `isGiven`, ensures logical solvability | `solution[9][9]` (const array), `board[9][9]` (array/ref), `isGiven[9][9]` (array/ref), `emptyTarget` (by value) | `void` |
| `findNextLogicalStep` | Ahmed Ismail | Core C++ | Finds one 100%-certain cell (Box/Row/Col Hidden Single or Naked Single) + plain-English reason | `board[9][9]` (const array), `outRow`, `outCol`, `outVal`, `outReason` (all by ref) | `bool` |
| `applyLogicalStep` | Ahmed Ismail | Core C++ | Places the deduced cell from `findNextLogicalStep` without removing any cell | `board[9][9]` (array/ref), `stepNum` (by ref), `outLogEntry` (by ref), `outRow`, `outCol` (by ref) | `bool` |
| `drawSolverLogPanel` | Ahmed Ismail | `raylib` UI | Renders the scrollable Step-by-Step Solver Explanation Log card with clipping (`BeginScissorMode`) | `panelBounds` (by value), `solverLog` (const ref), `scrollOffset` (by ref), `font` (by value) | `void` |
| `isValidPlacement` | Kareem Mohammed | Core C++ | Checks row, column, and 3Ã—3 box conflicts (ignoring `(row, col)` itself) and writes exact conflict reason | `board[9][9]` (const array), `row`, `col`, `val` (by value), `conflictMsg` (by ref) | `bool` |
| `applyPlayerMove` | Kareem Mohammed | Core C++ | Protects given cells, validates rules, updates `board`, increments `moveCount` | `board[9][9]` (array/ref), `isGiven[9][9]` (const array), `row`, `col`, `val` (by value), `moveCount` (by ref), `feedbackMsg` (by ref) | `bool` |
| `erasePlayerCell` | Kareem Mohammed | Core C++ | Clears a player-entered cell to `0`; rejects given cells | `board[9][9]` (array/ref), `isGiven[9][9]` (const array), `row`, `col` (by value), `feedbackMsg` (by ref) | `bool` |
| `provideHint` | Kareem Mohammed | Core C++ | Finds a safe hint from `solution` or alerts if an earlier player move blocks solvability | `board[9][9]` (array/ref), `solution[9][9]` (const array), `isGiven[9][9]` (const array), `hintCount` (by ref), `outRow`, `outCol`, `outVal`, `hintMsg` (by ref) | `bool` |
| `drawBoardHighlightsAndCells` | Kareem Mohammed | `raylib` UI | Draws cell fills (crosshair row/col/box, same-digit, Hint green, Error red flash) and Given vs. Player digits | `board[9][9]`, `isGiven[9][9]` (const arrays), `selectedRow`, `selectedCol`, `errorRow`, `errorCol`, `hintRow`, `hintCol` (by value), `font` (by value) | `void` |
| `drawFeedbackToast` | Kareem Mohammed | `raylib` UI | Renders the modern status/conflict/hint toast card with contextual accent color | `bounds` (by value), `feedbackMsg` (by value), `isError` (by value), `font` (by value) | `void` |
| `isBoardCompleteAndValid` | Omar Mohamed | Core C++ | Verifies 0 empty cells and full 9Ã—9 row/column/box validity | `board[9][9]` (const array) | `bool` |
| `validatePlayerName` | Omar Mohamed | Core C++ | Rejects empty, whitespace-only, or oversized player names | `rawName` (by value), `cleanName` (by ref), `errMsg` (by ref) | `bool` |
| `parseAndValidateInt` | Omar Mohamed | Core C++ | Parses text string; rejects letters, symbols, negatives, and out-of-range values | `rawText` (by value), `minVal`, `maxVal` (by value), `outNum` (by ref), `errMsg` (by ref) | `bool` |
| `handleStartScreenInput` / `handleGameInput` | Omar Mohamed | Controller | Handles mouse/keyboard/text-box events, routes to Core Engine, manages screen state & Auto-Solve timer | Game arrays & UI state variables (by ref) | `void` |
| `drawTextInputBox` | Omar Mohamed | `raylib` UI | Draws a modern rounded text box with active focus border, blinking cursor, and placeholder text | `bounds` (by value), `text`, `placeholder` (by value), `isFocused` (by value), `font` (by value) | `void` |
| `drawNumberPadAndActions` | Omar Mohamed | `raylib` UI | Draws the `3Ã—3` Number Pad (`1â€“9`), Erase, Hint, Next Step, and Auto-Solve action buttons | `panelOrigin` (by value), `mousePos` (by value), `font` (by value) | `void` |
| `isValidCoordAndValue` | Mostafa Al Zarka | Core C++ | Checks whether `row`, `col`, and `val` are strictly within valid `1â€“9` (or `0â€“8`) bounds | `row` (by value), `col` (by value), `val` (by value) | `bool` |
| `isCellEditable` | Mostafa Al Zarka | Core C++ | Returns `true` only if `(row, col)` is in bounds and `isGiven[row][col]` is `false` | `isGiven[9][9]` (const array), `row` (by value), `col` (by value) | `bool` |
| `resetGameStats` | Mostafa Al Zarka | Core C++ | Resets `moveCount`, `hintCount`, and `stepCount` back to `0` for a New Game | `moveCount` (by ref), `hintCount` (by ref), `stepCount` (by ref) | `void` |
| `drawRoundedButton` | Mostafa Al Zarka | `raylib` UI | Reusable modern rounded pill button with hover tint and centered font label | `bounds` (by value), `label` (by value), `isHovered` (by value), `isPrimary` (by value), `font` (by value) | `void` |
| `drawStartScreen` | Mostafa Al Zarka | `raylib` UI | Renders modern welcome card, rules summary, difficulty pills, and inline error layout | `playerName`, `customText`, `selectedDiff`, `errMsg` (by value), `font` (by value) | `void` |
| `drawBoardGridAndLabels` | Mostafa Al Zarka | `raylib` UI | Draws outer board card, `1â€“9` row/col labels, thin 1px cell dividers, bold 3px 3Ã—3 borders, and legend | `gridX`, `gridY`, `cellSize` (by value), `font` (by value) | `void` |
| `initializeBoard` | Abdrahman Abukhalil | Core C++ | Resets all 81 cells of `board` to `0` and `isGiven` to `false` | `board[9][9]` (array/ref), `isGiven[9][9]` (array/ref) | `void` |
| `copyBoard` | Abdrahman Abukhalil | Core C++ | Copies all 81 values from `src[9][9]` to `dest[9][9]` | `src[9][9]` (const array), `dest[9][9]` (array/ref) | `void` |
| `countEmptyCells` | Abdrahman Abukhalil | Core C++ | Counts how many cells in `board[9][9]` currently equal `0` | `board[9][9]` (const array) | `int` |
| `isEmptyCountInRange` | Abdrahman Abukhalil | Core C++ | Checks whether requested empty-cell count is strictly within `[40, 81]` | `count` (by value) | `bool` |
| `drawTopHeaderBar` | Abdrahman Abukhalil | `raylib` UI | Draws modern top bar with Title, Player Name badge, Empty Left, Moves, Hints, New Game & Exit buttons | `playerName` (by value), `emptyLeft`, `moveCount`, `hintCount` (by value), `font` (by value) | `void` |
| `drawVictoryAndExitModals` | Abdrahman Abukhalil | `raylib` UI | Renders dimmed backdrop (`ColorAlpha`) with Victory summary modal or Exit Confirmation (Yes/No) modal | `screenState`, `playerName`, `moveCount`, `hintCount` (by value), `font` (by value) | `void` |

---

## 9. 14-Day Schedule: Console-First â†’ `raylib`-On-Top (10 Dec â†’ 24 Dec 2026)

> [!IMPORTANT]
> **Two Built-In Checkpoints:** Complete a **playable Console MVP by 14 Dec** (zero deadline risk!) and **freeze `raylib` features by 21 Dec** so Report, Video, and Viva prep finish calmly by **23 Dec**.

| Dates | Phase | Concrete Milestones & Owners |
| :--- | :--- | :--- |
| **10 â€“ 11 Dec** *(Days 1â€“2)* | **TA Approval & Contract Lock** | **All:** Get Eng. Mohamed Salah's approval on Section 2's 4 items and lock Section 8 function signatures (zero `cin`/`cout` in Core!). **Ahmed:** Create shared Git repo. **Mostafa:** Study [raylib_guide.md](./raylib_guide.md) & pick 2026 color palette + `.ttf` font. |
| **11 â€“ 14 Dec** *(Days 2â€“5)* | **Phase 1: All 5 Build Core Engine + Console MVP** | **Ahmed:** Generator + Carver + Logical Solver. **Kareem:** Rules + Move/Erase + Hint. **Omar:** Win check + input validators + thin Console `main()`. **Mostafa:** `isValidCoordAndValue`, `isCellEditable`, `resetGameStats`. **Abdrahman:** `initializeBoard`, `copyBoard`, `countEmptyCells`, `isEmptyCountInRange` + Report skeleton. â†’ **Playable Console MVP done by 14 Dec!** |
| **15 â€“ 17 Dec** *(Days 6â€“8)* | **Phase 2A: All 5 Build `raylib` Core GUI** | **Ahmed:** `raylib` window/font shell. **Mostafa:** `drawRoundedButton`, `drawStartScreen`, `drawBoardGridAndLabels`. **Kareem:** `drawBoardHighlightsAndCells`, `drawFeedbackToast`. **Omar:** `drawTextInputBox`, `drawNumberPadAndActions`, and `raylib` input/state loop. **Abdrahman:** `drawTopHeaderBar`, `drawVictoryAndExitModals`. |
| **18 â€“ 19 Dec** *(Days 9â€“10)* | **Phase 2B: Bonus, Challenge & 2026 Polish** | **Ahmed:** `drawSolverLogPanel` (scrollable `BeginScissorMode` log) + Auto-Solve wiring. **Kareem + Omar:** Wire Hint highlights & red conflict flash timers. **Mostafa + Abdrahman:** Align typography, spacing, legend, and modals across all screens. |
| **20 â€“ 21 Dec** *(Days 11â€“12)* | **QA Stress Testing & Code Audit** | **Abdrahman:** Execute all 12 test cases (breaking every input intentionally!) and capture clean GUI screenshots. **Ahmed:** Code quality audit (zero globals, header comments, pass-by-value/ref check, clean compile on target compiler). **Feature Freeze: 21 Dec night.** |
| **22 â€“ 23 Dec** *(Days 13â€“14)* | **Report, README, Video & Mock Viva** | **Abdrahman (Lead) + All:** Finalize 5+ page Report (each member writes their algorithm theory & verifies their rows in the function table), write `README.txt` (with `raylib` build steps), record & upload â‰¤5:00 Demo Video (test link in incognito!), package zip, and run a 20-minute **mock Individual Discussion**. |
| **24 Dec** *(Deadline)* | **Final Submission** | Double-check zip contents, Drive video permissions, and submit early! |

---

## 10. QA Test Plan & Submission Checklist

### 10.1 Required Test Case Blueprint (Minimum 10 Cases for Report)
Record in an **`Input | Expected Output | Actual Output | Pass/Fail`** table (rubric requires â‰¥10 cases, â‰¥4 invalid-input cases, â‰¥2 edge cases):

| # | Category | Scenario to Test | Expected Behavior |
| :---: | :--- | :--- | :--- |
| 1 | Normal | Valid player name + Easy/Medium/Hard selection + Start | Game screen opens with player name, stats, and valid 9Ã—9 puzzle (`40â€“81` empty cells). |
| 2 | Normal | Select empty cell + enter valid digit `1â€“9` (keyboard or pad) | Digit appears in player style; empty count drops by 1; move count increments. |
| 3 | Normal | Overwrite a previously player-entered cell with a new valid digit | Cell updates cleanly with zero false self-conflict. |
| 4 | Invalid Input (1) | Blank or whitespace-only player name on Start Screen | Blocked with inline red error message; game does not start. |
| 5 | Invalid Input (2) | Non-numeric / symbol / out-of-range custom empty count (`abc`, `-5`, `15`, `90`) | Rejected with clear `40â€“81` range message; no crash. |
| 6 | Invalid Input (3) | Pressing letters/symbols (`k`, `@`) while a grid cell is selected | Rejected with clear error toast; cell unchanged. |
| 7 | Invalid Input (4) | Placing a digit that conflicts with row, column, or 3Ã—3 box | Rejected; cell flashes red briefly; toast names exact row/col/box conflict. |
| 8 | Invalid Input (5) | Trying to edit or erase a locked Given (starting) cell | Blocked with "fixed clue cannot be modified" message; original clue intact. |
| 9 | Edge Case (1) | Re-entering the same digit already inside a player cell OR erasing a player cell | Handled cleanly with no false self-conflict or crash. |
| 10 | Edge Case (2) | Filling the 81st (final) valid cell on the board | Full-board validity check passes; dimmed Victory Modal displays player name & final stats. |
| 11 | Bonus (Hint) | Clicking Hint (both on a clean board AND after a locally-valid-but-globally-wrong move) | Either places/suggests a safe guaranteed-correct digit or alerts the player to the blocking earlier entry. |
| 12 | Challenge (Solver) | Clicking Next Logical Step / Auto-Solve on a generated puzzle | Deduces every remaining cell without removing any cell, logging row/col/box explanations step by step. |

### 10.2 Pre-Submission Checklist
- [ ] **TA Approval Recorded:** Written confirmation from Eng. Mohamed Salah for `raylib`, any extra standard headers, multi-file zip packaging, and GUI input validation.
- [ ] **Build & Code Quality:** Compiles cleanly on the agreed compiler; zero global variables; header comment on every function (purpose, parameters, return value); zero crashes.
- [ ] **Report (â‰¥5 pages, given template):**
  - [ ] Introduction & algorithm theory written in the team's own words.
  - [ ] Complete Function List & Workload table (name, purpose, by-value/by-reference parameters, author).
  - [ ] â‰¥10 Test Cases table (with â‰¥4 invalid inputs & â‰¥2 edge cases).
  - [ ] Sample GUI Screenshots: Start screen, Gameplay (with crosshair highlight), Invalid Input/Conflict toast, Victory modal, Exit Confirmation modal, Hint & Step-by-Step Solver log.
  - [ ] Real challenges faced & how the team solved them + Conclusion + References.
  - [ ] Public Google Drive Demo Video link inserted.
- [ ] **`README.txt`:** Short game description, compiler/IDE & step-by-step `raylib` build/run instructions, controls, how to run a demo, and Demo Video link.
- [ ] **Demo Video (â‰¤5:00 strict cap):** Covers every mandatory feature, invalid input handling, game completion + replay/exit, Hint, and Step-by-Step Solver. Link tested in an incognito browser.
- [ ] **Zip Package:** Contains `.cpp`/`.h` source files, `.ttf` font asset, build/project file, Report, and `README.txt`.
- [ ] **Individual Discussion Ready:** All 5 members can explain their own C++ functions, justify pass-by-value vs. pass-by-reference, and make small live edits on request.

