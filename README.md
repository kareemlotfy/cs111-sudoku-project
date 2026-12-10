# CS111 Term Project — Project [6]: Sudoku (`raylib` Edition)

**Course:** C-CS111 — Introduction to Computing & Programming (Fall 2026)  
**Institution:** Egypt University of Informatics — Faculty of Computing & Information Sciences  
**Support TA:** Eng. Mohamed Salah  
**Submission Deadline:** 24 December 2026  

## Team Members
- **Ahmed Ismail** — Algorithms, `raylib` Setup & Integration Lead
- **Kareem Mohammed** — Core Rules, Validation & Hint Engineer
- **Omar Mohamed** — Game Controller & Input Validation Engineer
- **Mostafa Al Zarka** — Modern 2026 UI Renderer & Visual Designer
- **Abdrahman Abukhalil** — Core Utilities, QA, Report & Demo Lead

## Project Documentation
- [Product Requirements Document (PRD) & Team Task Split](docs/sudoku_prd.md)
- [Complete `raylib` Learning & Reference Guide](docs/raylib_guide.md)

## Development Strategy
We follow a **Console-First → `raylib`-On-Top** workflow:
1. **Phase 1 (10–14 Dec):** Build and unit-test the pure C++ Core Engine (zero `cin`/`cout`, zero global variables) plus a playable Console MVP.
2. **Phase 2 (15–19 Dec):** Layer the modern 2026 `raylib` GUI, Hint button, and Step-by-Step Logical Solver panel on top of the Core Engine.
3. **Phase 3 (20–24 Dec):** Execute the 12-case QA test plan, finalize the 5+ page Report, `README.txt`, and ≤5-minute Demo Video.
