# CS111 Term Project — Project [6]: Sudoku (raylib Edition)

**Course:** C-CS111 (Fall 2026) | **University:** Egypt University of Informatics  
**Support TA:** Eng. Mohamed Salah  
**Team:** Ahmed Ismail, Kareem Mohammed, Omar Mohamed, Mostafa Al Zarka, Abdrahman Abukhalil

---

## 1. Game Description

A modern **9×9 Sudoku** desktop game written in modular C++ with a pure procedural **Core Engine** and a **raylib GUI**.

### Key Features
- Random valid solution generation
- Logically solvable puzzle carving (`40–64` empty cells)
- Row, column, and 3×3 conflict detection
- Given-cell protection
- Live stats tracking
- Crosshair and same-digit highlighting
- Hint engine (guaranteed-correct digit)
- Step-by-Step Logical Solver with plain-English explanations

---

## 2. Compiler / IDE & How to Compile and Run

| Component | Version / Details |
| :--- | :--- |
| **IDE** | Code::Blocks 25.03 |
| **Compiler** | `g++ 16.2.0` (MSYS2 UCRT64) |
| **Library** | `raylib 6.2` |
| **Required Sources** | `src/main.cpp`, `src/core/*.cpp`, `src/ui/*.cpp` |
| **Optional Font** | `assets/fonts/Inter-Regular.ttf` |

> **Note:** Always run the executable from the **project root folder**.  
> If `assets/fonts/Inter-Regular.ttf` is missing, the game automatically falls back to `C:/Windows/Fonts/segoeui.ttf`, and then to raylib's built-in font. The game still runs without the optional font file.

### Quick Run (Prebuilt Executable)
A static Windows build is located at the project root. Run from CMD or PowerShell:

```powershell
.\sudoku.exe
```

### Build & Run from Source (raylib GUI)

#### Prerequisites
- `g++ 16.2.0` available in `PATH` (default MSYS2 UCRT64 path: `C:\msys64\ucrt64\bin`)
- `raylib` headers (`raylib.h`) and library (`libraylib.a`), default path: `C:/raylib/raylib/src`

> **Important — Adjust Paths to Your Installation:**
> - If MSYS2 is installed somewhere other than `C:\msys64`, update `C:\msys64\ucrt64\bin` in the `PATH` command below.
> - If raylib is installed somewhere other than `C:/raylib/raylib/src`, update **both** the `-I` and `-L` paths in the `g++` command.
> - If `g++` is already in your `PATH`, you can skip the `PATH` command.

#### CMD (from project root)
```bat
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
g++ -std=c++17 -static src/main.cpp src/core/*.cpp src/ui/*.cpp -I C:/raylib/raylib/src -L C:/raylib/raylib/src -o sudoku.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\sudoku.exe
```

#### PowerShell (from project root)
```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
g++ -std=c++17 -static src/main.cpp src/core/*.cpp src/ui/*.cpp -I C:/raylib/raylib/src -L C:/raylib/raylib/src -o sudoku.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\sudoku.exe
```

#### Alternative (VS Code)
Open the project folder and press **`Ctrl+Shift+B`** (uses `.vscode/tasks.json`).

---

## 3. Controls & Input Format

### Start Screen
| Control | Details |
| :--- | :--- |
| **Player Name Box** | Type name (`1–16` chars; letters, digits, spaces, and underscores only; blank/space-only names are rejected). |
| **Difficulty Presets** | Click **Easy** (`40`), **Medium** (`48`), or **Hard** (`55`). |
| **Custom Empty Cells** | Digits only, strictly within `40–64`. |
| **Start Game** | Click **"Start Game"** or press `Enter` to begin. |

### Gameplay
| Action | Input |
| :--- | :--- |
| **Select Cell** | Left-click any cell or use `Arrow` keys |
| **Enter Digit** | Press keys `1–9` or click the **3×3 Number Pad** |
| **Erase Cell** | Press `Backspace` / `Delete` / `0`, or click **"Erase"** |
| **Hint** | Click **"Hint"** for a guaranteed-correct digit (or alert) |
| **Logical Solver** | Click **"Next Logical Step"** or **"Auto-Solve Steps"** |
| **New Game / Exit** | Top header buttons (`Exit` asks Yes/No) |
| **Exit Confirmation** | Press `Esc` to open the Exit confirmation dialog |

---

## 4. How to Run a Quick Demo

1. Launch the program from the project root folder:
   ```powershell
   .\sudoku.exe
   ```
2. **Test invalid input:** Click **Start Game** with a blank name, or enter `90` in **Custom**.
3. Enter your name, pick a **Difficulty** (or **Custom**), and click **Start Game**.
4. Click an empty cell and try entering a conflicting digit to see the error.
5. Click **Hint** and **Next Logical Step** (or **Auto-Solve Steps**) to watch the solver fill the board with step-by-step explanations.
6. Verify the **Victory Modal** appears, then test **New Game** or **Exit** (Yes/No).

---

## 5. Demo Video Link

- **URL:** [Watch Demo Video (Google Drive)](https://drive.google.com/file/d/1iB4ZupRQ-wN3EREmic0YEGjJKI4WYFuh/view?usp=sharing)
- **Access:** Anyone with the link can view *(tested in incognito browser)*
- **Duration:** `2 min 55 secs` *(≤ 5 minutes)*
