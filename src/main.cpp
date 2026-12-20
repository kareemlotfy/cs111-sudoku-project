// Core Engine includes:
#include "core/board_utils.h"
#include "core/cell_helpers.h"
#include "core/rules_and_hints.h"
#include "core/win_and_input.h"
#include "core/generator_solver.h"

// Phase 2 raylib GUI includes:
#include "raylib.h"
#include "ui/ui_theme.h"
#include "ui/ui_app_solver.h"
#include "ui/ui_layout.h"
#include "ui/ui_board_cells.h"
#include "ui/ui_controls.h"
#include "ui/ui_header_modals.h"

#include <cstring>
#include <string>
#include <vector>

/*
 * File: src/main.cpp
 * Owner: Omar Mohamed (with Ahmed Ismail for integration & review)
 * Layer: Application Entry Point (Phase 2: raylib Game Loop)
 *
 * Local State Owned Inside main() (ZERO global variables!):
 *   - board[9][9], solution[9][9], isGiven[9][9]
 *   - playerName, customText, selectedDiff, activeField, emptyTarget
 *   - moveCount, hintCount, stepCount
 *   - selectedRow, selectedCol, errorRow, errorCol, hintRow, hintCol
 *   - screenState, feedbackMsg, feedbackIsError, solverLog, timers
 */

int main()
{
    // 1. Initialize raylib window and load UI font
    Font uiFont{};
    initAppWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Sudoku - CS111 raylib Edition",
                  "assets/fonts/Inter-Regular.ttf", uiFont);

    // 2. Game state (strictly local to main, zero globals)
    int board[SIZE][SIZE];
    int solution[SIZE][SIZE];
    int userNotes[SIZE][SIZE] = {{0}};
    int solverNotes[SIZE][SIZE] = {{0}};
    bool isGiven[SIZE][SIZE];
    initializeBoard(board, isGiven);
    initializeBoard(solution, isGiven);
    bool notesMode = false;

    std::string playerName = "";
    std::string customText = "";
    std::string errMsg = "";
    std::string feedbackMsg = "Select a cell and enter a digit (1-9).";
    bool feedbackIsError = false;

    int selectedDiff = DIFF_EASY;
    int activeField = 0; // 0 = Name box, 1 = Custom count box
    int emptyTarget = EMPTY_EASY;

    int moveCount = 0;
    int hintCount = 0;
    int stepCount = 0;

    int selectedRow = -1, selectedCol = -1;
    int errorRow = -1, errorCol = -1;
    int hintRow = -1, hintCol = -1;
    float errorTimer = 0.0f;
    float hintTimer = 0.0f;

    std::vector<std::string> solverLog;
    float logScrollOffset = 0.0f;
    bool autoSolving = false;
    float autoSolveTimer = 0.0f;

    ScreenState screenState = START;
    bool shouldExitApp = false;
    bool windowCloseHandled = false;

    // Right-hand panel layout rectangles
    const Rectangle toastBounds = { 672.0f, 80.0f, 512.0f, 44.0f };
    const Vector2 controlsOrigin = { 672.0f, 138.0f };
    const Rectangle solverLogBounds = { 672.0f, 412.0f, 512.0f, 328.0f };

    // 3. Main raylib frame loop
    while (!shouldExitApp)
    {
        // Intercept window 'X' button so PLAYING state shows the Exit Confirmation Modal
        if (WindowShouldClose() && !windowCloseHandled)
        {
            windowCloseHandled = true;
            if (screenState == PLAYING)
            {
                autoSolving = false;
                screenState = CONFIRM_EXIT;
            }
            else
            {
                shouldExitApp = true;
            }
        }
        // --- Update / Input ---
        if (screenState == START)
        {
            if (handleStartScreenInput(playerName, customText, selectedDiff, activeField,
                                       emptyTarget, screenState, errMsg))
            {
                // Generate fresh puzzle and reset all session state
                initializeBoard(board, isGiven);
                resetGameStats(moveCount, hintCount, stepCount);
                generateCompleteBoard(solution);
                createPuzzle(solution, board, isGiven, emptyTarget);
                std::memset(userNotes, 0, sizeof(userNotes));
                initNotesFromBoard(board, solverNotes);
                notesMode = false;

                selectedRow = -1; selectedCol = -1;
                errorRow = -1;    errorCol = -1;
                hintRow = -1;     hintCol = -1;
                errorTimer = 0.0f;
                hintTimer = 0.0f;
                solverLog.clear();
                logScrollOffset = 0.0f;
                autoSolving = false;
                autoSolveTimer = 0.0f;
                feedbackMsg = "Game started! Select a cell to begin.";
                feedbackIsError = false;
            }
        }
        else
        {
            handleGameInput(board, solution, isGiven,
                            userNotes, solverNotes, notesMode,
                            selectedRow, selectedCol,
                            errorRow, errorCol,
                            hintRow, hintCol,
                            errorTimer, hintTimer,
                            moveCount, hintCount, stepCount,
                            feedbackMsg, feedbackIsError,
                            solverLog, logScrollOffset,
                            autoSolving, autoSolveTimer,
                            screenState, shouldExitApp,
                            controlsOrigin);
        }

        // --- Render ---
        BeginDrawing();

        if (screenState == START)
        {
            drawStartScreen(playerName, customText, selectedDiff, errMsg, uiFont);
            drawTextInputBox(START_NAME_BOX, playerName, "Enter your name (max 16 chars)...",
                             activeField == 0, uiFont);
            drawTextInputBox(START_CUSTOM_BOX, customText, "40 - 64",
                             activeField == 1, uiFont);
        }
        else
        {
            ClearBackground(COLOR_BACKGROUND);

            drawTopHeaderBar(playerName, countEmptyCells(board), moveCount, hintCount, stepCount, uiFont);

            // White card fill behind the 9x9 board before drawing cell highlights
            DrawRectangleRounded(BOARD_CARD, 0.04f, 12, COLOR_CARD);

            drawBoardHighlightsAndCells(board, isGiven, selectedRow, selectedCol,
                                        errorRow, errorCol, hintRow, hintCol, uiFont);
            drawBoardNotes(board, userNotes, uiFont);
            drawBoardGridAndLabels(GRID_X, GRID_Y, CELL_SIZE, uiFont);

            drawFeedbackToast(toastBounds, feedbackMsg, feedbackIsError, uiFont);
            drawNumberPadAndActions(controlsOrigin, GetMousePosition(), notesMode, uiFont);
            drawSolverLogPanel(solverLogBounds, solverLog, logScrollOffset, uiFont);

            drawVictoryAndExitModals(screenState, playerName, moveCount, hintCount, stepCount, uiFont);
        }

        EndDrawing();
    }

    // 4. Clean shutdown
    shutdownAppWindow(uiFont);
    return 0;
}
