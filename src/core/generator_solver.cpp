#include "generator_solver.h"
#include "board_utils.h"
#include "rules_and_hints.h"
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
 *   - <random>, <cstring>, <algorithm>, <string>
 *
 * Dependency Functions Called:
 *   - From board_utils.h:
 *       * initializeBoard(board, isGiven)
 *       * copyBoard(solution, board)
 *       * countEmptyCells(board)
 *       * isEmptyCountInRange(emptyTarget)
 *       * getBoxIndex(row, col)
 *   - From rules_and_hints.h:
 *       * isValidPlacement(board, row, col, val, conflictMsg)
 *
 * Functions to Implement Here:
 *   - generateCompleteBoard (solution)
 *   - createPuzzle (calls initializeBoard, copyBoard, isEmptyCountInRange, countEmptyCells)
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

void createCandidates(const int board[SIZE][SIZE]) {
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

void createCandidatesStep(const int board[SIZE][SIZE]) {
    int usedRow[SIZE] = {0}, usedCol[SIZE] = {0}, usedBox[SIZE] = {0};

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] != 0) {
                int bit = 1 << board[r][c];
                int b = getBoxIndex(r, c);
                usedRow[r] |= bit;
                usedCol[c] |= bit;
                usedBox[b] |= bit;
            }
        }
    }

    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == 0) {
                int b = getBoxIndex(r, c);
                cand[r][c] = ~(usedRow[r] | usedCol[c] | usedBox[b]) & 0x3FE;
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

bool updateCandBox(int invBit, int b) {
    bool changes = false;
    for (int r = BOX[b][0]; r < BOX[b][0] + 3; r++) {
        for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
            int before = cand[r][c];
            cand[r][c] &= invBit;
            if (cand[r][c] != before) changes = true;
        }
    }
    return changes;
}

// Helper to avoid repeating row/col/box candidate removal in nakedSingle and hiddenSingle
void clearSolvedCellFromCand(int r, int c, int bit) {
    int invBit = ~bit;
    int b = getBoxIndex(r, c);
    updateCandRow(invBit, r);
    updateCandCol(invBit, c);
    updateCandBox(invBit, b);
    cand[r][c] = 0;
}

bool nakedSingle(int &emptyCells, int *outR = nullptr, int *outC = nullptr, int *outV = nullptr, string *outReason = nullptr) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (__builtin_popcount(cand[r][c]) == 1) {
                int bit = cand[r][c];
                if (outR) *outR = r;
                if (outC) *outC = c;
                if (outV) *outV = __builtin_ctz(bit);
                if (outReason) *outReason = "Naked Single";
                clearSolvedCellFromCand(r, c, bit);
                emptyCells--;
                return true;
            }
        }
    }
    return false;
}

bool hiddenSingle(int &emptyCells, int *outR = nullptr, int *outC = nullptr, int *outV = nullptr, string *outReason = nullptr) {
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
                if (outReason) *outReason = "Hidden Single in Row " + to_string(r + 1);
                clearSolvedCellFromCand(r, lastC, bit);
                emptyCells--;
                return true;
            }
        }
    }

    // Check columns
    for (int c = 0; c < SIZE; c++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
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
                if (outReason) *outReason = "Hidden Single in Col " + to_string(c + 1);
                clearSolvedCellFromCand(lastR, c, bit);
                emptyCells--;
                return true;
            }
        }
    }

    // Check 3x3 boxes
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
                if (outReason) *outReason = "Hidden Single in Box " + to_string(b + 1);
                clearSolvedCellFromCand(lastR, lastC, bit);
                emptyCells--;
                return true;
            }
        }
    }

    return false;
}

bool hasPair(int masks[SIZE], int n, int &idx1, int &idx2) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (masks[i] == masks[j]) {
                idx1 = i;
                idx2 = j;
                return true;
            }
        }
    }
    return false;
}

bool nakedPair(string *outLog = nullptr) {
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

        if (hasPair(masks, n, c1, c2)) {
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
                    *outLog = "Naked Pair {" + to_string(d1) + "," + to_string(d2) + "} in Row " + to_string(r + 1);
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
        if (hasPair(masks, n, r1, r2)) {
            int invMask = ~masks[r1];
            for (int r = 0; r < SIZE; r++) {
                if (r == lastRows[r1] || r == lastRows[r2]) continue;
                int before = cand[r][c];
                cand[r][c] &= invMask;
                if (cand[r][c] != before) changes = true;
            }
            if (changes) {
                if (outLog) {
                    int d1 = __builtin_ctz(masks[r1]);
                    int d2 = __builtin_ctz(masks[r1] ^ (1 << d1));
                    *outLog = "Naked Pair {" + to_string(d1) + "," + to_string(d2) + "} in Col " + to_string(c + 1);
                }
                return true;
            }
        }
    }

    for (int b = 0; b < SIZE; b++) {
        n = 0;
        int i1, i2;
        for (int r = BOX[b][0]; r < BOX[b][0] + 3; r++) {
            for (int c = BOX[b][1]; c < BOX[b][1] + 3; c++) {
                if (__builtin_popcount(cand[r][c]) == 2) {
                    masks[n] = cand[r][c];
                    lastRows[n] = r;
                    lastCols[n] = c;
                    n++;
                }
            }
        }
        if (hasPair(masks, n, i1, i2)) {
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
                    *outLog = "Naked Pair {" + to_string(d1) + "," + to_string(d2) + "} in Box " + to_string(b + 1);
                }
                return true;
            }
        }
    }
    return false;
}

int hasParallelRow(int bit, int r, int c1, int c2) {
    for (int i = r + 1; i < SIZE; i++) {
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
    for (int i = c + 1; i < SIZE; i++) {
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

bool xWing(string *outLog = nullptr) {
    // Check parallel rows
    bool changes = false;
    for (int r = 0; r < SIZE; r++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int c1 = -1, c2 = -1;

            for (int c = 0; c < SIZE; c++) {
                if (cand[r][c] & bit) {
                    cnt++;
                    if (cnt == 1) c1 = c;
                    else c2 = c;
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
                        *outLog = "X-Wing on " + to_string(d) + " (Rows " + to_string(r + 1) + "," + to_string(r2 + 1) + ")";
                    }
                    return true;
                }
            }
        }
    }

    // Check parallel columns
    for (int c = 0; c < SIZE; c++) {
        for (int d = 1; d <= SIZE; d++) {
            int bit = 1 << d;
            int cnt = 0;
            int r1 = -1, r2 = -1;

            for (int r = 0; r < SIZE; r++) {
                if (cand[r][c] & bit) {
                    cnt++;
                    if (cnt == 1) r1 = r;
                    else r2 = r;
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
                        *outLog = "X-Wing on " + to_string(d) + " (Cols " + to_string(c + 1) + "," + to_string(c2 + 1) + ")";
                    }
                    return true;
                }
            }
        }
    }

    return false;
}

bool checkHumanLogic(const int board[SIZE][SIZE], int dif, int emptyCells) {
    createCandidates(board);
    bool changes = true;
    while (emptyCells && changes) {
        changes = false;
        if (dif >= 0) {
            if (nakedSingle(emptyCells)) changes = true;
            if (hiddenSingle(emptyCells)) changes = true;
        }
        if (dif >= 1) {
            if (nakedPair()) changes = true;
        }
        if (dif >= 2) {
            if (xWing()) changes = true;
        }
    }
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
void seedDiagonalBoxes(int solution[SIZE][SIZE]) {
    int nums[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};

    for (int b = 0; b <= 8; b += 4) { // b = 0 (top-left), 4 (center), 8 (bottom-right)
        int rw = BOX[b][0];
        int cl = BOX[b][1];
        int i = 0;

        shuffle(nums, nums + SIZE, rng);

        for (int r = rw; r < rw + 3; r++) {
            for (int c = cl; c < cl + 3; c++) {
                solution[r][c] = nums[i];
                int bit = (1 << nums[i]);

                row[r] |= bit;
                col[c] |= bit;
                box[b] |= bit;
                i++;
            }
        }
    }
}

// Step 2: Fill the remaining 54 empty cells using randomized bitmask backtracking
bool fillRemainingCells(int solution[SIZE][SIZE], int idx = 3) {
    if (idx == 81) return true;

    int r = idx / 9;
    int c = idx % 9;
    int b = getBoxIndex(r, c);

    if (solution[r][c] != 0) {
        return fillRemainingCells(solution, idx + 1);
    }

    int free = ~(row[r] | col[c] | box[b]) & 0x3FE;
    if (!free) return false;

    int options[9], cnt = 0;
    while (free) {
        int bit = free & -free;
        options[cnt] = __builtin_ctz(bit);
        cnt++;
        free ^= bit;
    }

    shuffle(options, options + cnt, rng);

    for (int i = 0; i < cnt; i++) {
        solution[r][c] = options[i];
        int bit = 1 << options[i];

        row[r] |= bit;
        col[c] |= bit;
        box[b] |= bit;

        if (fillRemainingCells(solution, idx + 1)) return true;

        solution[r][c] = 0;
        row[r] ^= bit;
        col[c] ^= bit;
        box[b] ^= bit;
    }

    return false;
}

// Copies the solved grid's bitmasks into the working board masks before digging.
void copyBitmask() {
    memcpy(boardRow, row, sizeof(row));
    memcpy(boardCol, col, sizeof(col));
    memcpy(boardBox, box, sizeof(box));
}

// Counts valid completions of `board` using MRV (Minimum Remaining Values) backtracking.
void countSolutions(int board[SIZE][SIZE], int &solutions) {
    int minIdx = -1, minMask = 0, minCnt = 10;
    for (int idx = 0; idx < SIZE * SIZE; idx++) {
        int r = idx / 9;
        int c = idx % 9;
        if (board[r][c]) continue;

        int b = getBoxIndex(r, c);
        int free = ~(boardRow[r] | boardCol[c] | boardBox[b]) & 0x3FE;
        int cnt = __builtin_popcount(free);

        if (cnt == 0) return;
        if (cnt < minCnt) {
            minCnt = cnt;
            minIdx = idx;
            minMask = free;
            if (cnt == 1) break;
        }
    }

    if (minIdx == -1) {
        solutions++;
        return;
    }

    int r = minIdx / 9, c = minIdx % 9, b = getBoxIndex(r, c);
    while (minMask && solutions < 2) {
        int bit = minMask & -minMask;
        int num = __builtin_ctz(bit);

        board[r][c] = num;
        boardRow[r] |= bit;
        boardCol[c] |= bit;
        boardBox[b] |= bit;

        countSolutions(board, solutions);

        board[r][c] = 0;
        boardRow[r] ^= bit;
        boardCol[c] ^= bit;
        boardBox[b] ^= bit;

        minMask ^= bit;
    }
}

// Digs up to `emptyTarget` cells from `board` in random order while preserving a unique solution.
bool MRVCellRemoval(int board[SIZE][SIZE], bool isGiven[SIZE][SIZE], int emptyTarget) {
    int cells[81];
    for (int i = 0; i < 81; i++) cells[i] = i;
    shuffle(cells, cells + 81, rng);

    int i = 0, cnt = 0;
    int dif = (emptyTarget >= 55 ? 2 : emptyTarget >= 48 ? 1 : 0);

    while (i < 81 && emptyTarget > 0) {
        int r = cells[i] / 9;
        int c = cells[i] % 9;
        int b = getBoxIndex(r, c);

        int num = board[r][c];
        int bit = 1 << num;

        board[r][c] = 0;
        isGiven[r][c] = false;
        boardRow[r] ^= bit;
        boardCol[c] ^= bit;
        boardBox[b] ^= bit;

        int solutions = 0;
        countSolutions(board, solutions);
        if (solutions != 1 || !checkHumanLogic(board, dif, cnt + 1)) {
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
bool generateCompleteBoard(int solution[SIZE][SIZE]) {
    reset(solution);
    seedDiagonalBoxes(solution);
    return fillRemainingCells(solution);
}

void createPuzzle(int solution[SIZE][SIZE], int board[SIZE][SIZE], bool isGiven[SIZE][SIZE], int emptyTarget) {
    // Validate requested empty count using Abdrahman's range helper [40, 64]
    if (!isEmptyCountInRange(emptyTarget)) {
        if (emptyTarget < MIN_EMPTY_CELLS) emptyTarget = MIN_EMPTY_CELLS;
        if (emptyTarget > MAX_EMPTY_CELLS) emptyTarget = MAX_EMPTY_CELLS;
    }

    initializeBoard(board, isGiven);

    int targetDif = (emptyTarget >= 55 ? 2 : emptyTarget >= 48 ? 1 : 0);
    const int MAX_ATTEMPTS = (targetDif == 0) ? 10 : 45;
    int bestBoard[SIZE][SIZE], bestSolution[SIZE][SIZE];
    bool bestIsGiven[SIZE][SIZE];
    int bestScore = -1;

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

        // Determine the true minimum technique tier required to solve this puzzle:
        // 0 = Singles only, 1 = requires Naked Pair, 2 = requires X-Wing
        int actualTier = 0;
        if (targetDif >= 1 && !checkHumanLogic(board, 0, dug)) {
            actualTier = 1;
            if (targetDif >= 2 && !checkHumanLogic(board, 1, dug)) {
                actualTier = 2;
            }
        }

        // Return immediately once we hit both the requested empty count AND target technique tier
        if (hitTarget && actualTier == targetDif) {
            return;
        }

        // Score candidates so fallback prefers higher technique tier first, then closer empty count
        int score = actualTier * 100 + dug;
        if (score > bestScore) {
            bestScore = score;
            copyBoard(board, bestBoard);
            copyBoard(solution, bestSolution);
            memcpy(bestIsGiven, isGiven, sizeof(bestIsGiven));
        }
    }

    // Fallback: return the highest-tier valid puzzle we managed to dig
    copyBoard(bestSolution, solution);
    copyBoard(bestBoard, board);
    memcpy(isGiven, bestIsGiven, sizeof(bestIsGiven));
}

bool findNextLogicalStep(const int board[SIZE][SIZE], int &outRow, int &outCol, int &outVal, string &outReason) {
    outRow = -1;
    outCol = -1;
    outVal = 0;
    outReason = "";

    int dummyEmpty = countEmptyCells(board);
    if (dummyEmpty == 0) {
        outReason = "Board is already complete";
        return false;
    }

    // Verify existing entries have no rule conflict using Kareem's isValidPlacement
    string conflictMsg;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] != 0 && !isValidPlacement(board, r, c, board[r][c], conflictMsg)) {
                outReason = "Board contains a rule conflict";
                return false;
            }
        }
    }

    createCandidatesStep(board);

    // Guard against dead-end empty cells caused by an earlier wrong player move
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            if (board[r][c] == 0 && cand[r][c] == 0) {
                outReason = "Dead end at (" + to_string(r + 1) + ", " + to_string(c + 1) + ") - erase wrong entries first";
                return false;
            }
        }
    }

    // Loop so Naked Pair / X-Wing candidate eliminations unlock a cell.
    // IMPORTANT: If a Naked Pair or X-Wing was required to reduce candidates, report that
    // technique as the reason (do NOT call it a "Naked Single", because on the visible
    // board without notes the cell still has 2+ direct candidates!).
    string lastElimLog = "";
    while (true) {
        string stepReason;

        // 1. Naked Single (only called "Naked Single" if no Pair/X-Wing elimination was needed)
        if (nakedSingle(dummyEmpty, &outRow, &outCol, &outVal, &stepReason)) {
            outReason = lastElimLog.empty() ? "Naked Single (8 digits in row/col/box)" : lastElimLog;
            return true;
        }

        // 2. Hidden Single
        if (hiddenSingle(dummyEmpty, &outRow, &outCol, &outVal, &stepReason)) {
            outReason = lastElimLog.empty() ? stepReason : (lastElimLog + " -> " + stepReason);
            return true;
        }

        // 3. Naked Pair or 4. X-Wing (eliminates candidates in `cand`, then loops to place the unlocked cell)
        string elimLog;
        if (nakedPair(&elimLog) || xWing(&elimLog)) {
            lastElimLog = elimLog;
            continue;
        }

        break;
    }

    outReason = "No logical step found";
    return false;
}

bool applyLogicalStep(int board[SIZE][SIZE], int &stepNum, string &outLogEntry, int &outRow, int &outCol) {
    int val = 0;
    string reason;

    if (!findNextLogicalStep(board, outRow, outCol, val, reason)) {
        outLogEntry = reason;
        return false;
    }

    board[outRow][outCol] = val;
    stepNum++;
    outLogEntry = "Step " + to_string(stepNum) + ": Row " + to_string(outRow + 1)
                + ", Col " + to_string(outCol + 1) + " = " + to_string(val)
                + " | " + reason;
    return true;
}
