#include "generator_solver.h"
#include "board_utils.h"
#include <random>
#include <cstring>
#include <algorithm>
#include <string>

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

int cand[SIZE][SIZE];

void createCandidates(int board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == 0) {
                int b = getBoxIndex(r, c);
                int free = ~(boardRow[r] | boardCol[c] | boardBox[b]) & 0x3FE;
                cand[r][c] = free;
            } else {
                cand[r][c] = 0;
            }
        }
    }
}

void createCandidatesStep(int board[SIZE][SIZE]) {
    int row[SIZE], col[SIZE], box[SIZE];
    memset(row, 0, sizeof(int) * SIZE);
    memset(col, 0, sizeof(int) * SIZE);
    memset(box, 0, sizeof(int) * SIZE);

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] != 0) {
                int bit = 1 << board[r][c];
                int b = getBoxIndex(r, c);
                row[r] |= bit;
                col[c] |= bit;
                box[b] |= bit;
            }
        }
    }

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == 0) {
                int b = getBoxIndex(r, c);
                cand[r][c] = ~(row[r] | col[c] | box[b]) & 0x3FE;
            } else {
                cand[r][c] = 0;
            }
        }
    }
}


bool updateCandRow(int invBit, int row1, int row2 = -1) {
    bool changes = false;
    for (int c = 0; c < SIZE; c++) {
        int before = cand[row1][c];
        cand[row1][c] &= invBit;
        if (cand[row1][c] != before) changes = true;

        if (row2 != -1) {
            before = cand[row2][c];
            cand[row2][c] &= invBit;
            if (cand[row2][c] != before) changes = true;
        }
    }
    return changes;
}

bool updateCandCol(int invBit, int col1, int col2 = -1) {
    bool changes = false;
    for (int r = 0; r < SIZE; r++) {
        int before = cand[r][col1];
        cand[r][col1] &= invBit;
        if (cand[r][col1] != before) changes = true;
        if (col2 != -1) {
            before = cand[r][col2];
            cand[r][col2] &= invBit; 
            if (cand[r][col2] != before) changes = true;
        }
    }
    return changes;
}

bool updateCandBox(int invBit, int box) {
    bool changes = false;
    for (int r = BOX[box][0]; r < BOX[box][0]+3; r++) {
        for (int c = BOX[box][1]; c < BOX[box][1]+3; c++) {
            int before = cand[r][c];
            cand[r][c] &= invBit;
            if (cand[r][c] != before) changes = true;
        }
    }
    return changes;
}

bool nakedSingle(int& emptyCells, int* outR = nullptr, int* outC = nullptr, int* outV = nullptr, string* outReason = nullptr) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (__builtin_popcount(cand[r][c]) == 1) {
                int bit = cand[r][c];
                if (outR) *outR = r;
                if (outC) *outC = c;
                if (outV) *outV = __builtin_ctz(bit);
                if (outReason) *outReason = "Naked Single";
                int b = getBoxIndex(r, c);
                bit = ~bit;
                updateCandRow(bit, r);
                updateCandCol(bit, c);
                updateCandBox(bit, b);
                emptyCells--;
                return true;
            }
        }
    }
    return false;
}

bool hiddenSingle(int& emptyCells, int* outR = nullptr, int* outC = nullptr, int* outV = nullptr, string* outReason = nullptr) {
    // Check rows
    for (int r = 0; r < SIZE; r++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int lastC = -1;
            for (int c = 0; c < SIZE; c++) {
                if (bit & cand[r][c]) {
                    cnt++;
                    lastC = c;
                }
                if (cnt > 1) break;
            }
            if (cnt == 1) {
                if (outR) *outR = r;
                if (outC) *outC = lastC;
                if (outV) *outV = d;
                if (outReason) *outReason = "Hidden Single (Row)";

                bit = ~bit;
                int b = (r / 3) * 3 + (lastC / 3);
                updateCandRow(bit, r);
                updateCandCol(bit, lastC);
                updateCandBox(bit, b);
                cand[r][lastC] = 0;
                emptyCells--;
                return true;
            }
        }
    }

    // Check col
    for (int c = 0; c < SIZE; c++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0 ;
            int lastR = -1;
            for (int r = 0; r < SIZE; r++) {
                if (bit & cand[r][c]) {
                    cnt++;
                    lastR = r;
                }
                if (cnt > 1) break;
            }
            if (cnt == 1) {
                if (outR) *outR = lastR;
                if (outC) *outC = c;
                if (outV) *outV = d;
                if (outReason) *outReason = "Hidden Single (Column)";

                bit = ~bit;
                int b = (lastR / 3) * 3 + (c / 3);
                updateCandRow(bit, lastR);
                updateCandCol(bit, c);
                updateCandBox(bit, b);
                cand[lastR][c] = 0;
                emptyCells--;
                return true;
            }
        }
    }

    // check box
    for (int b = 0; b < SIZE; b++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int lastR = -1, lastC = -1;
            for (int r = BOX[b][0]; r < BOX[b][0] + 3; r++) {
                for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                    if (bit & cand[r][c]) {
                        cnt++;
                        lastR = r;
                        lastC = c;
                    }
                    if (cnt > 1) break;
                }
                if (cnt > 1) break;
            }
            if (cnt == 1) {
                if (outR) *outR = lastR;
                if (outC) *outC = lastC;
                if (outV) *outV = d;
                if (outReason) *outReason = "Hidden Single (Box)";

                bit = ~bit;
                updateCandRow(bit, lastR);
                updateCandCol(bit, lastC);
                updateCandBox(bit, b);
                cand[lastR][lastC] = 0;
                emptyCells--;
                return true;
            }
        }
    }

    return false;
}

bool hasPair(int masks[SIZE], int n, int& idx1, int& idx2) {
    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            if (masks[i] == masks[j]) {
                idx1 = i;
                idx2 = j;
                return true;
            }
        }
    }
    return false;
}

bool nakedPair(string* outLog = nullptr) {
    int masks[SIZE], lastRows[SIZE], lastCols[SIZE], n;
    bool changes = false;
    for (int r = 0; r < SIZE; r++) {
        n = 0;
        int c1, c2;
        for (int c = 0; c < SIZE; c++) {
            if (__builtin_popcount(cand[r][c]) == 2) {
                masks[n] = cand[r][c];
                lastCols[n] = c;
                n++;
            }
        }

        if (hasPair(masks, n, c1, c2)){
            int invMask = ~masks[c1];
            for (int c = 0; c < SIZE; c++) {
                if (c == lastCols[c1] || c == lastCols[c2]) continue;
                int before = cand[r][c];
                cand[r][c] &= invMask;
                if (cand[r][c] != before) changes = true;
            }
            if (changes) {
                if (outLog) {
                    int d1 = __builtin_ctz(masks[c1]);
                    int d2 = __builtin_ctz(masks[c1] ^ (1 << d1));
                    *outLog = "Naked Pair {" + to_string(d1) + "," + to_string(d2) + "} in Row "
                            + to_string(r + 1) + " (cols " + to_string(lastCols[c1] + 1) + ","
                            + to_string(lastCols[c2] + 1) + ") eliminates them from the rest of Row "
                            + to_string(r + 1);
                }
                return true;
            }
        }
    }

    for (int c = 0; c < SIZE; c++) {
        n = 0;
        int r1, r2;
        for (int r = 0; r < SIZE; r++) {
            if (__builtin_popcount(cand[r][c]) == 2) {
                masks[n] = cand[r][c];
                lastRows[n] = r;
                n++;
            }
        }
        if (hasPair(masks, n, r1, r2)){
            int invMask = ~masks[r1];
            for (int r = 0; r < SIZE; r++) {
                if (r == lastRows[r1] || r == lastRows[r2]) continue;
                int before = cand[r][c];
                cand[r][c] &= invMask;
                if (cand[r][c] != before) changes = true;
            }
            if (changes){
                if (outLog) {
                    int d1 = __builtin_ctz(masks[r1]);
                    int d2 = __builtin_ctz(masks[r1] ^ (1 << d1));
                    *outLog = "Naked Pair {" + to_string(d1) + "," + to_string(d2) + "} in Col "
                            + to_string(c + 1) + " (rows " + to_string(lastRows[r1] + 1) + ","
                            + to_string(lastRows[r2] + 1) + ") eliminates them from the rest of Col "
                            + to_string(c + 1);
                }
                return true;
            }
        }
    }

    for (int b = 0; b < SIZE; b++) {
        n = 0;
        int i1, i2;
        for (int r = BOX[b][0]; r < BOX[b][0]+3; r++) {
            for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                if (__builtin_popcount(cand[r][c]) == 2) {
                    masks[n] = cand[r][c];
                    lastRows[n] = r;
                    lastCols[n] = c;
                    n++;
                }
            }
        }
        if (hasPair(masks, n, i1, i2)){
            int invMask = ~masks[i1];
            for (int r = BOX[b][0]; r < BOX[b][0] + 3; r++) {
                for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                    if ((r == lastRows[i1] && c == lastCols[i1]) || (r == lastRows[i2] && c == lastCols[i2])) continue;
                    int before = cand[r][c];
                    cand[r][c] &= invMask;
                    if (cand[r][c] != before) changes = true;
                }
            }

            if (changes) {
                if (outLog) {
                    int d1 = __builtin_ctz(masks[i1]);
                    int d2 = __builtin_ctz(masks[i1] ^ (1 << d1));
                    *outLog = "Naked Pair {" + to_string(d1) + "," + to_string(d2) + "} in Box "
                            + to_string(b + 1) + " eliminates them from the rest of Box "
                            + to_string(b + 1);
                }
                return true;
            }
        }
    }
    return false;
}

int hasParallelRow(int bit, int r, int c1, int c2) {
    for (int i = r+1; i < SIZE; i++) {
        int cnt = 0;
        for (int c = 0; c < SIZE; c++) {
            if (cand[i][c] & bit) {
                cnt++;
            }
            if (cnt > 2) break;
        }

        if (cnt == 2 && (cand[i][c1] & bit) && (cand[i][c2] & bit)) {
            for (int tr = 0; tr < SIZE; tr++) {
                if (tr == r || tr == i) continue;
                if ((cand[tr][c1] & bit) || (cand[tr][c2] & bit)) return i;

            }
        }
    }
    return -1;
}

int hasParallelCol(int bit, int c, int r1, int r2) {
    for (int i = c+1; i < SIZE; i++) {
        int cnt = 0;
        for (int r = 0; r < SIZE; r++) {
            if (cand[r][i] & bit) {
                cnt++;
            }
            if (cnt > 2) break;
        }

        if (cnt == 2 && (cand[r1][i] & bit) && (cand[r2][i] & bit)) {
            for (int tc = 0; tc < SIZE; tc++) {
                if (tc == c || tc == i) continue;
                if ((cand[r1][tc] & bit) || (cand[r2][tc] & bit)) return i;
            }
        }
    }
    return -1;
}

bool xWing(string* outLog = nullptr) {
    // check parallel row
    bool changes = false;
    for (int r = 0; r < SIZE; r++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int c1 = -1, c2 = -1;

            for (int c = 0; c < SIZE; c++) {
                if (cand[r][c] & bit) {
                    cnt++;
                    if (cnt == 1) {
                        c1 = c;
                    } else {
                        c2 = c;
                    }
                }
                if (cnt > 2) break;
            }
            
            if (cnt == 2) {
                int r2 = hasParallelRow(bit, r, c1, c2);
                if (r2 == -1) continue;
                int invBit = ~bit;
                changes |= updateCandCol(invBit, c1, c2);
                cand[r][c1] |= bit;
                cand[r2][c1] |= bit;
                cand[r][c2] |= bit;
                cand[r2][c2] |= bit;
                if (changes) {
                    if (outLog) {
                        *outLog = "X-Wing for " + to_string(d) + " in Rows (" + to_string(r + 1) + ","
                                + to_string(r2 + 1) + ") & Cols (" + to_string(c1 + 1) + "," + to_string(c2 + 1)
                                + ") eliminates " + to_string(d) + " from other cells in Cols ("
                                + to_string(c1 + 1) + "," + to_string(c2 + 1) + ")";
                    }
                    return true;
                }
            }
            
        }
    }
    
    // check parallel column
    for (int c = 0; c < SIZE; c++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int r1 = -1, r2 = -1;

            for (int r = 0; r < SIZE; r++) {
                if (cand[r][c] & bit) {
                    cnt++;
                    if (cnt == 1) {
                        r1 = r;
                    } else {
                        r2 = r;
                    }
                }
                if (cnt > 2) break;
            }

            
            if (cnt == 2) {
                int c2 = hasParallelCol(bit, c, r1, r2);
                if (c2 == -1) continue;
                int invBit = ~bit;
                changes |= updateCandRow(invBit, r1, r2);
                cand[r1][c] |= bit;
                cand[r2][c] |= bit;
                cand[r1][c2] |= bit;
                cand[r2][c2] |= bit;
                if (changes) {
                    if (outLog) {
                        *outLog = "X-Wing for " + to_string(d) + " in Cols (" + to_string(c + 1) + ","
                                + to_string(c2 + 1) + ") & Rows (" + to_string(r1 + 1) + "," + to_string(r2 + 1)
                                + ") eliminates " + to_string(d) + " from other cells in Rows ("
                                + to_string(r1 + 1) + "," + to_string(r2 + 1) + ")";
                    }
                    return true;
                }
            }
            
        }
    }

    return false;
}

bool checkHumanLogic(int board[SIZE][SIZE], int dif, int emptyCells) {
    createCandidates(board);
    bool changes = true;
    while (emptyCells && changes) {
        changes = false;
        if (dif >= 0) {
            if (nakedSingle(emptyCells)) {
                changes = true;
                // cout << "Naked Single" << endl;
            }
            if (hiddenSingle(emptyCells)) {
                changes = true;
                // cout << "Hidden Single" << endl;
            }
        }

        if (dif >= 1) {
            if (nakedPair()) {
                changes = true;
                // cout << "Naked Pair" << endl;
            }
        }

        if (dif >= 2) {
            if (xWing()) {
                changes = true;
                // cout << "X-Wing" << endl;
            }
        }
 
    }

    // if (emptyCells != 0) {
    //     cout << "Human logic couldn't solve it" << endl;
    // }

    return (emptyCells == 0);
}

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
bool MRVCellRemoval(int board[SIZE][SIZE], bool isGiven[SIZE][SIZE], int emptyTarget) {
    // Build a randomized visit order across all 81 cells
    int cells[81];
    for (int i = 0; i < 81; i++) cells[i] = i;
    shuffle(cells, cells + 81, rng);

    int i = 0, cnt = 0;
    int dif = (emptyTarget >= 56? 2 : emptyTarget >= 48? 1 : 0);

    // Attempt cell removals until `emptyTarget` cells are cleared or all 81 cells have been tested
    while (i < 81 && emptyTarget) {
        int r = cells[i] / 9;
        int c = cells[i] % 9;
        int b = getBoxIndex(r, c);

        int num = board[r][c];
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
        if (solutions != 1 || !checkHumanLogic(board, dif, cnt+1)) {
            board[r][c] = num;
            isGiven[r][c] = true;
            boardRow[r] |= bit;
            boardCol[c] |= bit;
            boardBox[b] |= bit;
        } else {
            emptyTarget--;
            cnt++;
        }

        i++;
    }

    return emptyTarget == 0;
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
    const int MAX_ATTEMPTS = 10;
    int bestBoard[SIZE][SIZE], bestSolution[SIZE][SIZE];
    bool bestIsGiven[SIZE][SIZE];
    int bestEmpty = -1;

    for (int attempt = 0; attempt < MAX_ATTEMPTS; attempt++) {
        if (attempt > 0 && attempt % 3 == 0) {
            generateCompleteBoard(solution); // try a fresh solved grid every 3 misses
        }

        copyBoard(solution, board);
        copyBitmask();
        for (int r = 0; r < SIZE; r++)
            for (int c = 0; c < SIZE; c++)
                isGiven[r][c] = true;

        bool hitTarget = MRVCellRemoval(board, isGiven, emptyTarget);
        int dug = countEmptyCells(board);

        if (hitTarget) return;

        if (dug > bestEmpty) {
            bestEmpty = dug;
            copyBoard(board, bestBoard);
            copyBoard(solution, bestSolution);
            memcpy(bestIsGiven, isGiven, sizeof(bestIsGiven));
            
        }
    }

    // Fallback: return the closest valid puzzle we managed to dig
    copyBoard(bestSolution, solution);
    copyBoard(bestBoard, board);
    memcpy(isGiven, bestIsGiven, sizeof(bestIsGiven));
}

bool findNextLogicalStep(int board[SIZE][SIZE], int& outRow, int& outCol, int& outVal, string& outReason) {
    createCandidatesStep(board);

    int dummyEmpty = 0;
    for (int r = 0; r < SIZE; r++)
        for (int c = 0; c < SIZE; c++)
            if (board[r][c] == 0) dummyEmpty++;

    outRow = -1;
    outCol = -1;
    outVal = 0;
    outReason = "";

    // 1. Naked Single
    if (nakedSingle(dummyEmpty, &outRow, &outCol, &outVal, &outReason)) {
        return true;
    }

    // 2. Hidden Single
    if (hiddenSingle(dummyEmpty, &outRow, &outCol, &outVal, &outReason)) {
        return true;
    }

    // 3. Naked Pair (candidate elimination only — no digit placement)
    if (nakedPair(&outReason)) {
        return true;
    }

    // 4. X-Wing (candidate elimination only — no digit placement)
    if (xWing(&outReason)) {
        return true;
    }

    outReason = "No logical step found";
    return false;
}

bool applyLogicalStep(int board[SIZE][SIZE], int stepNum, string& outLogEntry, int& outRow, int& outCol) {
    int val = 0;
    string reason;

    if (!findNextLogicalStep(board, outRow, outCol, val, reason)) {
        outLogEntry = "Step " + to_string(stepNum) + ": " + reason;
        return false;
    }

    if (val != 0) {
        // Naked Single or Hidden Single: place the digit on the board
        board[outRow][outCol] = val;
        outLogEntry = "Step " + to_string(stepNum) + ": " + reason
                    + " | Place " + to_string(val)
                    + " at (" + to_string(outRow + 1) + ", " + to_string(outCol + 1) + ")";
    } else {
        // Naked Pair or X-Wing: this step only eliminates candidates
        outLogEntry = "Step " + to_string(stepNum) + ": " + reason;
    }
    return true;
}