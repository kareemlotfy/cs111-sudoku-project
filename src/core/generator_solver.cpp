#include "generator_solver.h"
#include "board_utils.h"
#include <random>
#include <cstring>
#include <algorithm>
#include <random>

/*
 * File: src/core/generator_solver.cpp
 * Owner: Ahmed Ismail
 * Layer: Core Engine — Generator, Carver & Step-by-Step Logical Solver Implementations
 *
 * Dependencies Included:
 *   - "generator_solver.h"
 *   - "board_utils.h"     (Abdrahman)
 *   - "rules_and_hints.h" (Kareem)
 *   - <random>, <ctime>   (confirm TA approval)
 *
 * Dependency Functions Called:
 *   - From board_utils.h:
 *       * initializeBoard(board, isGiven)
 *       * copyBoard(solution, board)
 *       * countEmptyCells(board)
 *       * isEmptyCountInRange(emptyTarget)
 *
 * Functions to Implement Here:
 *   - generateCompleteBoard (solution)
 *   - createPuzzle (calls copyBoard, isEmptyCountInRange, countEmptyCells, findNextLogicalStep)
 *   - findNextLogicalStep (board)
 *   - applyLogicalStep (calls findNextLogicalStep)
 */


/*
Ahmed's Generation

Stage 1: Full Grid Generation — Seed the 3 diagonal 3x3 boxes randomly, then fill the remaining 54 cells using bitmask randomized backtracking.
Stage 1 Explanation: Created an array with numbers (1-9), shuffled them, and filled the 3 independent diagonal boxes. After that, used bitmasking to get all available options for each remaining cell, randomized them, and filled the board using backtracking until a valid Sudoku board was completed.

Stage 2: Iterative Digging — Remove cells in random order, running an MRV bitmask solver after each removal to ensure only 1 unique solution exists.

Stage 3: Difficulty Grading — Run a human-logic solver (Singles --> Pairs/Locked Candidates --> X-Wing) to verify the puzzle stays within your target difficulty tier.
*/

using namespace std;

// Anonymous namespace keeps helper functions private to this file (prevents naming collisions with teammates)
namespace {
// Local bitmasks tracking used digits (bits 1..9) per row, column, and 3x3 box
int row[SIZE], col[SIZE], box[SIZE];
int boardRow[SIZE], boardCol[SIZE], boardBox[SIZE];
static random_device rd;
static mt19937 rng(rd());
// Clears the board and all bitmasks back to 0 before generating a fresh board
void reset(int solution[SIZE][SIZE]) {
    memset(row, 0, sizeof(int) * SIZE);
    memset(col, 0, sizeof(int) * SIZE);
    memset(box, 0, sizeof(int) * SIZE);
    memset(solution, 0, sizeof(int) * SIZE * SIZE);
}

// Step 1: Fill diagonal boxes (0, 4, 8) with random permutations of 1..9
// Uses the shared BOX[][2] coordinates from board_utils.h
// These 3 boxes share zero rows or columns, so they never conflict with each other
void seedDiagonalBoxes(int solution[SIZE][SIZE]) {
    int nums[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    for (int b = 0; b <= 8; b += 4) { // b = 0 (top-left), 4 (center), 8 (bottom-right)
        int rw = BOX[b][0];
        int cl = BOX[b][1];
        int i = 0;

        shuffle(nums, nums + SIZE, rng);

        // Traverse the 3x3 box (3 steps down, 3 steps right)
        for (int r = rw; r < rw + 3; r++) {
            for (int c = cl; c < cl + 3; c++) {
                solution[r][c] = nums[i];
                int bit = (1 << nums[i]); // Create bitmask for digit nums[i]

                // Mark digit as used in its row, column, and box
                row[r] |= bit;
                col[c] |= bit;
                box[b] |= bit;
                i++;
            }
        }
    }
}

// Step 2: Fill the remaining 54 empty cells using randomized bitmask backtracking
// Starts at idx = 3 because cells 0, 1, 2 are already filled by Box 0
bool fillRemainingCells(int solution[SIZE][SIZE], int idx = 3) {
    if (idx == 81) return true; // Base case: all 81 cells are filled

    int r = idx / 9;                  // Current row (0..8)
    int c = idx % 9;                  // Current col (0..8)
    int b = getBoxIndex(r, c);    // Current 3x3 box index (0..8)

    // Skip cells already filled by the diagonal boxes
    if (solution[r][c] != 0) {
        return fillRemainingCells(solution, idx + 1);
    }

    // Combine used digits across row, col, and box; invert (~) to get free digits;
    // Mask with 0x3FE (binary 1111111110) to keep only bits 1 through 9
    int free = ~(row[r] | col[c] | box[b]) & 0x3FE;
    if (!free) return false; // Dead end: no valid digits available for this cell

    // Extract all set bits from `free` into a stack array of valid candidates
    int cand[9], cnt = 0;
    while (free) {
        int bit = free & -free;          // Isolate the lowest set bit
        cand[cnt] = __builtin_ctz(bit);  // Convert bit position to digit (1..9)
        cnt++;
        free ^= bit;                     // Clear the extracted bit
    }

    // Randomize valid candidates so every run generates a unique solution
    shuffle(cand, cand + cnt, rng);

    // Try each valid candidate recursively
    for (int i = 0; i < cnt; i++) {
        solution[r][c] = cand[i];
        int bit = 1 << cand[i];

        // Place digit: turn ON its bit in row, col, and box masks
        row[r] |= bit;
        col[c] |= bit;
        box[b] |= bit;

        if (fillRemainingCells(solution, idx + 1)) return true;

        // Backtrack: reset cell and turn OFF its bit using XOR (^=)
        solution[r][c] = 0;
        row[r] ^= bit;
        col[c] ^= bit;
        box[b] ^= bit;
    }

    return false; // Trigger backtracking to previous cell
}


// Copies the solved grid's bitmasks into the working board masks before digging.
void copyBitmask() {
    memcpy(boardRow, row, sizeof(row));
    memcpy(boardCol, col, sizeof(col));
    memcpy(boardBox, box, sizeof(box));
}

// Counts valid completions of `board` using MRV (Minimum Remaining Values) backtracking.
// Stops early once `solutions` reaches 2, since Stage 2 only checks for uniqueness (solutions == 1).
void countSolutions(int board[SIZE][SIZE], int& solutions) {
    // 1. Scan all empty cells to find the one with the fewest legal digits (MRV heuristic)
    int minIdx = -1, minMask = 0, minCnt = 10;
    for (int idx = 0; idx < SIZE * SIZE; idx++) {
        int r = idx / 9;
        int c = idx % 9;
        if (board[r][c]) continue; // Skip already-filled cells

        int b = getBoxIndex(r, c);
        int free = ~(boardRow[r] | boardCol[c] | boardBox[b]) & 0x3FE; // Bits 1..9 available for (r, c)
        int cnt = __builtin_popcount(free);

        if (cnt == 0) return; // Dead end: empty cell has no valid digits, backtrack immediately
        if (cnt < minCnt) {
            minCnt = cnt;
            minIdx = idx;
            minMask = free;
            if (cnt == 1) break; // Naked single (1 option) cannot be beaten; stop scanning
        }
    }

    // 2. Base case: no empty cells remain, meaning a complete valid solution was reached
    if (minIdx == -1) {
        solutions++;
        return;
    }

    // 3. Branch on each candidate digit for the most constrained cell (minIdx)
    int r = minIdx / 9, c = minIdx % 9, b = getBoxIndex(r, c);
    while (minMask && solutions < 2) {
        int bit = minMask & -minMask;   // Isolate the lowest set candidate bit
        int num = __builtin_ctz(bit);   // Convert bit position to digit (1..9)

        // Place candidate digit and mark its bit as used
        board[r][c] = num;
        boardRow[r] |= bit;
        boardCol[c] |= bit;
        boardBox[b] |= bit;

        countSolutions(board, solutions);

        // Backtrack: undo placement and clear bit from masks
        board[r][c] = 0;
        boardRow[r] ^= bit;
        boardCol[c] ^= bit;
        boardBox[b] ^= bit;

        minMask ^= bit; // Remove tested candidate from mask
    }
}

// Digs up to `emptyTarget` cells from `board` in random order while preserving a unique solution.
// Updates `isGiven` to mark which cells remain as starting clues.
void MRVCellRemoval(int solution[SIZE][SIZE], int board[SIZE][SIZE], bool isGiven[SIZE][SIZE], int emptyTarget) {
    // Build a randomized visit order across all 81 cells
    int cells[81];
    for (int i = 0; i < 81; i++) cells[i] = i;
    shuffle(cells, cells + 81, rng);

    int i = 0;

    // Attempt cell removals until `emptyTarget` cells are cleared or all 81 cells have been tested
    while (i < 81 && emptyTarget) {
        int r = cells[i] / 9;
        int c = cells[i] % 9;
        int b = getBoxIndex(r, c);

        int num = solution[r][c];
        int bit = 1 << num;

        // Tentatively remove the cell and clear its bit from row/col/box masks
        board[r][c] = 0;
        isGiven[r][c] = false;
        boardRow[r] ^= bit;
        boardCol[c] ^= bit;
        boardBox[b] ^= bit;

        // Verify the puzzle still has exactly 1 unique solution; restore the cell if ambiguous
        int solutions = 0;
        countSolutions(board, solutions);
        if (solutions != 1) {
            board[r][c] = num;
            isGiven[r][c] = true;
            boardRow[r] |= bit;
            boardCol[c] |= bit;
            boardBox[b] |= bit;
        } else {
            emptyTarget--;
        }

        i++;
    }
}

} // namespace

// Public contract exposed in generator_solver.h
// Orchestrates Stage 1 with purely local state (zero globals, zero I/O)
void generateCompleteBoard(int solution[SIZE][SIZE]) {
    reset(solution);
    seedDiagonalBoxes(solution);
    fillRemainingCells(solution);
}

// Stage 2: Iterative Digging — Copies the solved grid and removes up to `emptyTarget` cells
// in random order, verifying after each removal that the puzzle still has 1 unique solution.
void createPuzzle(int solution[SIZE][SIZE], int board[SIZE][SIZE], bool isGiven[SIZE][SIZE], int emptyTarget) {
    static random_device digRd;
    static mt19937 digRng(digRd());
    copyBoard(solution, board);
    copyBitmask();
    MRVCellRemoval(solution, board, isGiven, emptyTarget);
}