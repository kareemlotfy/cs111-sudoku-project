#include "generator_solver.h"
#include "board_utils.h"
#include "rules_and_hints.h"
#include <random>
#include <ctime>
#include <algorithm>
#include <random>
#include <cstring>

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
 *   - From rules_and_hints.h:
 *       * isValidPlacement(board, row, col, val, conflictMsg)
 *
 * Functions to Implement Here:
 *   - generateCompleteBoard (calls isValidPlacement)
 *   - createPuzzle (calls copyBoard, isEmptyCountInRange, countEmptyCells, findNextLogicalStep)
 *   - findNextLogicalStep (calls isValidPlacement)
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

// Clears the grid and all bitmasks back to 0 before generating a fresh board
void resetBoard(int grid[SIZE][SIZE], int row[SIZE], int col[SIZE], int box[SIZE]) {
    memset(grid, 0, sizeof(int) * SIZE * SIZE);
    memset(row, 0, sizeof(int) * SIZE);
    memset(col, 0, sizeof(int) * SIZE);
    memset(box, 0, sizeof(int) * SIZE);
}

// Step 1: Fill diagonal boxes (0, 4, 8) with random permutations of 1..9
// Uses the shared BOX[][2] coordinates from board_utils.h
// These 3 boxes share zero rows or columns, so they never conflict with each other
void seedDiagonalBoxes(int grid[SIZE][SIZE], int row[SIZE], int col[SIZE], int box[SIZE], mt19937& rng) {
    int nums[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    for (int b = 0; b <= 8; b += 4) { // b = 0 (top-left), 4 (center), 8 (bottom-right)
        int rw = BOX[b][0];
        int cl = BOX[b][1];
        int i = 0;

        shuffle(nums, nums + SIZE, rng);

        // Traverse the 3x3 box (3 steps down, 3 steps right)
        for (int r = rw; r < rw + 3; r++) {
            for (int c = cl; c < cl + 3; c++) {
                grid[r][c] = nums[i];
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
bool fillRemainingCells(int grid[SIZE][SIZE], int row[SIZE], int col[SIZE], int box[SIZE], mt19937& rng, int idx = 3) {
    if (idx == 81) return true; // Base case: all 81 cells are filled

    int r = idx / 9;                  // Current row (0..8)
    int c = idx % 9;                  // Current col (0..8)
    int b = getBoxIndex(r, c);    // Current 3x3 box index (0..8)

    // Skip cells already filled by the diagonal boxes
    if (grid[r][c] != 0) {
        return fillRemainingCells(grid, row, col, box, rng, idx + 1);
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

    // Randomize valid candidates so every run generates a unique board
    shuffle(cand, cand + cnt, rng);

    // Try each valid candidate recursively
    for (int i = 0; i < cnt; i++) {
        grid[r][c] = cand[i];
        int bit = 1 << cand[i];

        // Place digit: turn ON its bit in row, col, and box masks
        row[r] |= bit;
        col[c] |= bit;
        box[b] |= bit;

        if (fillRemainingCells(grid, row, col, box, rng, idx + 1)) return true;

        // Backtrack: reset cell and turn OFF its bit using XOR (^=)
        grid[r][c] = 0;
        row[r] ^= bit;
        col[c] ^= bit;
        box[b] ^= bit;
    }

    return false; // Trigger backtracking to previous cell
}

} // namespace

// Public contract exposed in generator_solver.h
// Orchestrates Stage 1 with purely local state (zero globals, zero I/O)
void generateFullBoard(int grid[SIZE][SIZE]) {
    random_device rd;
    mt19937 rng(rd());

    // Local bitmasks tracking used digits (bits 1..9) per row, column, and 3x3 box
    int row[SIZE], col[SIZE], box[SIZE];

    resetBoard(grid, row, col, box);
    seedDiagonalBoxes(grid, row, col, box, rng);
    fillRemainingCells(grid, row, col, box, rng);
}