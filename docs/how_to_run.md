# How to Clone, Build, and Run Sudoku (`raylib` Edition)

Step-by-step guide for running and testing the project on a fresh Windows or macOS machine.

---

## Step 1: Clone the Repository

Open a terminal (PowerShell, Git Bash, or macOS Terminal) and run:

```bash
git clone https://github.com/kareemlotfy/cs111-sudoku-project.git
cd cs111-sudoku-project
```

---

## Step 2: Install Compiler & `raylib`

### Option A — Windows (MSYS2 UCRT64 + `raylib`)
1. **Install MSYS2** from https://www.msys2.org/ (default location: `C:\msys64`).
2. Open **MSYS2 UCRT64** from the Start Menu and install `g++` and `make`:
   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make
   ```
3. **Install `raylib`** using one of these two methods:
   - **Method 1 (Standard project path — matches `.vscode/tasks.json`):**
     Install the official `raylib` Windows package or clone `raylib` into `C:\raylib\raylib` and build `src`:
     ```bash
     git clone https://github.com/raysan5/raylib.git C:/raylib/raylib
     cd C:/raylib/raylib/src
     mingw32-make PLATFORM=PLATFORM_DESKTOP
     ```
     Verify `C:\raylib\raylib\src\raylib.h` and `C:\raylib\raylib\src\libraylib.a` exist.
   - **Method 2 (MSYS2 `pacman` package):**
     ```bash
     pacman -S mingw-w64-ucrt-x86_64-raylib
     ```
     *(If using Method 2, omit `-I C:/raylib/raylib/src -L C:/raylib/raylib/src` when running `g++`.)*

### Option B — macOS (Homebrew + `clang++`)
```bash
brew install raylib
```

---

## Step 3: Build & Run the Game

### Method 1 — Using VS Code (Recommended)
1. Open the `cs111-sudoku-project` folder in **VS Code**.
2. Press **`Ctrl + Shift + B`** (Windows) or **`Cmd + Shift + B`** (macOS) to run the default build task in [`.vscode/tasks.json`](../.vscode/tasks.json).
3. Run the generated executable:
   - **Windows PowerShell:**
     ```powershell
     .\sudoku.exe
     ```
   - **macOS Terminal:**
     ```bash
     ./sudoku
     ```

### Method 2 — Using Terminal / PowerShell Directly

- **Windows (PowerShell):**
  ```powershell
  $env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
  g++ -std=c++17 -static -Wall -Wextra src/main.cpp src/core/*.cpp src/ui/*.cpp -I C:/raylib/raylib/src -L C:/raylib/raylib/src -o sudoku.exe -lraylib -lopengl32 -lgdi32 -lwinmm
  .\sudoku.exe
  ```
  > **Note:** The `-static` flag bundles the MinGW C++ runtime inside `sudoku.exe` so it runs without missing-DLL errors (`libgcc_s_seh-1.dll`).

- **macOS (Terminal):**
  ```bash
  clang++ -std=c++17 src/main.cpp src/core/*.cpp src/ui/*.cpp -I/opt/homebrew/include -L/opt/homebrew/lib -o sudoku -lraylib
  ./sudoku
  ```

---

## Step 4: Quick Feature Test Checklist

Once `sudoku.exe` opens:
1. **Start Screen:** Enter a player name (1–16 chars), choose **Easy (40)**, **Medium (48)**, **Hard (55)**, or **Custom (40–64)**, and click **Start Game**.
2. **Play & Validation:** Click any empty cell and type `1–9` (or use the on-screen Number Pad). Conflicting numbers flash red with a toast explaining the row/column/box conflict; given clues are protected.
3. **User Notes (Pencil Marks):** Click **Notes: OFF** to switch to **Notes: ON**, then press `1–9` to toggle personal notes inside empty cells. Use **Clear Notes** to clear them.
4. **Hint:** Click **Hint** to fill one valid cell from the solution (or warn if an earlier wrong entry blocks the solution).
5. **Step-by-Step Logical Solver:** Click **Next Step** or **Auto-Solve** to watch the solver deduce cells using **Naked Single**, **Hidden Single**, **Naked Pair**, and **X-Wing**, logging every step in the **Step-by-Step Solver Log**.
6. **Victory / Exit:** Completing all 81 valid cells opens the **Puzzle Solved!** modal; pressing **`Esc`** or clicking **Exit** opens the confirmation dialog.

---

## Troubleshooting

| Issue | Cause | Fix |
| :--- | :--- | :--- |
| `libgcc_s_seh-1.dll was not found` | Built without `-static` and `C:\msys64\ucrt64\bin` is not in Windows `PATH` | Rebuild with `-static` (included in `.vscode/tasks.json` and the command above) |
| `raylib.h: No such file or directory` | `raylib` is not at `C:/raylib/raylib/src` | Check the `raylib` path in Step 2 or update `-I` / `-L` to match your `raylib` folder |
| `g++` not recognized in PowerShell | MSYS2 UCRT64 `bin` is not in `PATH` | Run `$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH` first |
