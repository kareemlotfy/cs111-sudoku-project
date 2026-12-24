====================================================================
CS111 Term Project -- Project [6]: Sudoku (raylib Edition)
Course: C-CS111 (Fall 2026) | Egypt University of Informatics
Support TA: Eng. Mohamed Salah
Team: Ahmed Ismail, Kareem Mohammed, Omar Mohamed,
      Mostafa Al Zarka, Abdrahman Abukhalil
====================================================================

1. GAME DESCRIPTION
-------------------
A modern 9x9 Sudoku desktop game written in modular C++ with a pure
procedural Core Engine and a raylib GUI. Features include random valid
solution generation, logically solvable puzzle carving ([40-64] empty
cells), row/column/3x3 conflict detection, given-cell protection, live
stats, crosshair and same-digit highlighting, a Hint engine, and a
Step-by-Step Logical Solver with plain-English explanations.

2. COMPILER / IDE & HOW TO COMPILE AND RUN
------------------------------------------
IDE: Code::Blocks 25.03 | Compiler: g++ 16.2.0 (MSYS2 UCRT64)
Library: raylib 6.2
Important: Run the executable from the project root folder.

Required source files:
  src/main.cpp, src/core/*.cpp, src/ui/*.cpp

Optional font:
  assets/fonts/Inter-Regular.ttf
  If this file is missing, the game automatically falls back to
  C:/Windows/Fonts/segoeui.ttf, then to raylib's built-in font.
  The game still runs without the optional font file.

Prebuilt executable (static Windows build, placed at project root):
  Run from the project root folder in CMD or PowerShell:
    .\sudoku.exe

--------------------------------------------------------------------
Build & Run the raylib GUI (Main Submission)
--------------------------------------------------------------------
Prerequisites:
  - g++ 16.2.0 available in PATH (MSYS2 UCRT64: C:\msys64\ucrt64\bin)
  - raylib headers (raylib.h) and library (libraylib.a), default path:
    C:/raylib/raylib/src

IMPORTANT -- ADJUST PATHS TO YOUR INSTALLATION:
  - If MSYS2 is installed somewhere other than C:\msys64, change
    C:\msys64\ucrt64\bin in the PATH command below.
  - If raylib is installed somewhere other than C:/raylib/raylib/src,
    change BOTH the -I and -L paths in the g++ command below.
  - If g++ is already in your PATH, you can skip the PATH command.

From the project root folder in CMD:
  set "PATH=C:\msys64\ucrt64\bin;%PATH%"
  g++ -std=c++17 -static src/main.cpp src/core/*.cpp src/ui/*.cpp -I C:/raylib/raylib/src -L C:/raylib/raylib/src -o sudoku.exe -lraylib -lopengl32 -lgdi32 -lwinmm
  .\sudoku.exe

From the project root folder in PowerShell:
  $env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
  g++ -std=c++17 -static src/main.cpp src/core/*.cpp src/ui/*.cpp -I C:/raylib/raylib/src -L C:/raylib/raylib/src -o sudoku.exe -lraylib -lopengl32 -lgdi32 -lwinmm
  .\sudoku.exe

Alternative (VS Code):
  Open the project folder and press Ctrl+Shift+B (uses .vscode/tasks.json).

3. CONTROLS & INPUT FORMAT
--------------------------
Start Screen:
  - Player Name Box: Type name (1-16 chars; letters, digits, spaces,
    and underscores only; blank/space-only names rejected).
  - Difficulty Presets: Click Easy (40), Medium (48), or Hard (55).
  - Custom Empty Cells: Digits only, strictly within [40-64].
  - Click "Start Game" (or press Enter) to begin.

Gameplay:
  - Select Cell: Left-click any cell or use Arrow keys.
  - Enter Digit: Press keys 1-9 or click the 3x3 Number Pad.
  - Erase Cell: Press Backspace / Delete / 0, or click "Erase".
  - Hint: Click "Hint" for a guaranteed-correct digit (or alert).
  - Logical Solver: Click "Next Logical Step" or "Auto-Solve Steps".
  - New Game / Exit: Top header buttons (Exit asks Yes/No).
  - Press Esc to open the Exit confirmation dialog.

4. HOW TO RUN A QUICK DEMO
--------------------------
1. Launch the program from the project root folder:
     .\sudoku.exe
2. Test invalid input: click Start with a blank name, or enter 90 in Custom.
3. Enter your name, pick Difficulty (or Custom), and click Start Game.
4. Click an empty cell and try entering a conflicting digit to see the error.
5. Click "Hint" and "Next Logical Step" (or "Auto-Solve Steps") to watch
   the solver fill the board with step-by-step explanations.
6. Verify the Victory Modal appears, then test New Game or Exit (Yes/No).

5. DEMO VIDEO LINK (Google Drive, Public Access, <= 5 Minutes)
--------------------------------------------------------------
URL: https://drive.google.com/file/d/1iB4ZupRQ-wN3EREmic0YEGjJKI4WYFuh/view?usp=sharing
Access: Anyone with the link can view (tested in incognito browser)
Duration: 2 min 55 secs
