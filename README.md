# CS111 Term Project — Project [6]: Sudoku (`raylib` Edition)

**Course:** C-CS111 — Introduction to Computing & Programming (Fall 2026)  
**Institution:** Egypt University of Informatics — Faculty of Computing & Information Sciences  
**Support TA:** Eng. Mohamed Salah  
**Submission Deadline:** 24 December 2026  

## Team Members (Balanced Core Engine + `raylib` UI Ownership)
Every member contributes to **both** the pure C++ Core Engine and the `raylib` Design/UI layer, scaled to their skill level:
- **Ahmed Ismail** *(Advanced CP)* — Core: Generator, Carver & Step-by-Step Logical Solver · UI: `raylib` App Shell & Scrollable Solver Log
- **Kareem Mohammed** *(Intermediate)* — Core: Sudoku Rule Validation, Moves/Erase & Hint Engine · UI: Crosshair/Same-Digit Cell Highlights & Feedback Toast
- **Omar Mohamed** *(Intermediate)* — Core: Win Check, Input Validators & Event Controller · UI: Focused Text Input Boxes & Interactive Number Pad/Actions
- **Mostafa Al Zarka** *(Beginner)* — Core: Coordinate/Lock Helpers & Stats Reset · UI: Reusable Rounded Buttons, Start Screen & 9×9 Grid Borders/Labels
- **Abdrahman Abukhalil** *(Beginner)* — Core: 2D-Array Board Utilities & Range Check · UI: Top Stats Header Bar & Victory/Exit Modals *(+ QA, Report & Demo Lead)*

## Project Documentation
- [Product Requirements Document (PRD) & Team Task Split](docs/sudoku_prd.md)
- [Complete `raylib` Learning & Reference Guide](docs/raylib_guide.md)

## Development Strategy
We follow a **Console-First → `raylib`-On-Top** workflow:
1. **Phase 1 (10–14 Dec):** All 5 members build and unit-test their pure C++ Core Engine functions (zero `cin`/`cout`, zero global variables) plus a playable Console MVP.
2. **Phase 2 (15–19 Dec):** All 5 members build and wire their `raylib` 2026 GUI components on top of the Core Engine.
3. **Phase 3 (20–24 Dec):** Execute the 12-case QA test plan, finalize the 5+ page Report, `README.txt`, and ≤5-minute Demo Video.
