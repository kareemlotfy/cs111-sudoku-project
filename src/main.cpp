// Phase 1 (Console MVP) includes:
#include "core/board_utils.h"
#include "core/cell_helpers.h"
#include "core/rules_and_hints.h"
#include "core/win_and_input.h"
#include "core/generator_solver.h"

// Phase 2 (raylib GUI) includes:
// #include "raylib.h"
// #include "ui/ui_theme.h"
// #include "ui/ui_app_solver.h"
// #include "ui/ui_layout.h"
// #include "ui/ui_board_cells.h"
// #include "ui/ui_controls.h"
// #include "ui/ui_header_modals.h"

#include <iostream>
#include <string>
using namespace std;

/*
 * File: src/main.cpp
 * Owner: Omar Mohamed (with Ahmed Ismail for integration & review)
 * Layer: Application Entry Point (Phase 1: Console MVP -> Phase 2: raylib Game Loop)
 *
 * Local State Owned Inside main() (ZERO global variables!):
 *   - board[9][9], solution[9][9], isGiven[9][9]
 *   - playerName, emptyTarget, moveCount, hintCount, stepCount
 *   - selectedRow, selectedCol, errorRow, errorCol, hintRow, hintCol
 *   - screenState, feedbackMsg, solverLog, timers
 *
 * Dependency Functions Called Inside main() (in order):
 *   1. Startup:
 *      - initAppWindow(...)            [ui_app_solver.h - Ahmed]
 *      - initializeBoard(...)          [core/board_utils.h - Abdrahman]
 *      - resetGameStats(...)           [core/cell_helpers.h - Mostafa]
 *   2. Per-Frame Input & Update:
 *      - handleStartScreenInput(...)   [ui_controls.h - Omar]
 *      - handleGameInput(...)          [ui_controls.h - Omar]
 *   3. Per-Frame Draw (BeginDrawing -> EndDrawing):
 *      - drawStartScreen(...)          [ui_layout.h - Mostafa]
 *      - drawTextInputBox(...)         [ui_controls.h - Omar]
 *      - drawTopHeaderBar(...)         [ui_header_modals.h - Abdrahman] (uses countEmptyCells)
 *      - drawBoardHighlightsAndCells(...) [ui_board_cells.h - Kareem]
 *      - drawBoardGridAndLabels(...)   [ui_layout.h - Mostafa]
 *      - drawNumberPadAndActions(...)  [ui_controls.h - Omar]
 *      - drawFeedbackToast(...)        [ui_board_cells.h - Kareem]
 *      - drawSolverLogPanel(...)       [ui_app_solver.h - Ahmed]
 *      - drawVictoryAndExitModals(...) [ui_header_modals.h - Abdrahman]
 *   4. Shutdown:
 *      - shutdownAppWindow(...)        [ui_app_solver.h - Ahmed]
 */
// Prints 9x9 sudoku board with boxes;
void printBoard(const int board[9][9])
{
    cout << endl
         << "    1 2 3   4 5 6   7 8 9" << endl;
    cout << "  +-------+-------+-------+" << endl;
    for (int r = 0; r < 9; r++)
    {
        cout << r + 1 << " | ";
        for (int c = 0; c < 9; c++)
        {
            if (board[r][c] == 0) // print '.' for empty cells and the digit otherwise
                cout << ". ";
            else
                cout << board[r][c] << " ";

            if ((c + 1) % 3 == 0)
                cout << "| ";
        }
        cout << endl;
        if ((r + 1) % 3 == 0)
            cout << "  +-------+-------+-------+" << endl;
    }
}

int main()
{
    int board[9][9];
    int solution[9][9];
    bool isGiven[9][9];

    string rawInput;
    string playerName;
    string errMsg;
    string feedbackMsg;

    int emptyTarget = 40;
    int moveCount = 0;
    int hintCount = 0;
    int stepCount = 0;

    bool playAgain = true;

    while (playAgain)
    {
        // Reset board and stats for new game.
        initializeBoard(board, isGiven);
        resetGameStats(moveCount, hintCount, stepCount);

        // 1. Prompt and validate user for their name.
        while (true)
        {
            cout << "Enter player name (max 16 chars): ";
            getline(cin, rawInput);
            if (validatePlayerName(rawInput, playerName, errMsg))
                break;
            cout << "Error : " << errMsg << endl;
        }

        // 2. Prompt and validate Empty cell Count (40-81).
        while (true)
        {
            cout << "Enter number of empty cells (40-81): ";
            getline(cin, rawInput);
            if (parseAndValidateInt(rawInput, 40, 81, emptyTarget, errMsg))
                break;
            cout << "Error : " << errMsg << endl;
        }

        // 3. Generate solution and fill empty cells to create puzzle.
        generateCompleteBoard(solution);
        createPuzzle(solution, board, isGiven, emptyTarget);

        cout << endl
             << "Welcome, " << playerName << "! Empty cells: " << countEmptyCells(board) << endl;

        // runs game until 81 cells are filled.
        while (!isBoardCompleteAndValid(board))
        {
            printBoard(board);
            cout << "Empty left: " << countEmptyCells(board)
                 << "| Moves: " << moveCount
                 << "| Hints: " << hintCount << endl;
            cout << "Options: [1] Place number  [2] Erase cell  [3] Hint  [4] Next logical step  [5] Exit" << endl;
            cout << "Choose option (1-5): ";
            getline(cin, rawInput);
            int choice = 0;
            if (!parseAndValidateInt(rawInput, 1, 5, choice, errMsg))
            {
                cout << "Error: " << errMsg << endl;
                continue;
            }
            // Option 5 : Exit Game
            if (choice == 5)
            {
                cout << "Exiting game." << endl;
                return 0;
            }
            // Option 3 : Request a hint from the solution
            else if (choice == 3)
            {
                int hRow = 0, hCol = 0, hVal = 0;
                provideHint(board, solution, isGiven, hintCount, hRow, hCol, hVal, feedbackMsg);
                cout << feedbackMsg << endl;
                continue;
            }
            else if (choice == 4)
            {
                int sRow = 0, sCol = 0;
                string logEntry;
                if (applyLogicalStep(board, stepCount, logEntry, sRow, sCol))
                {
                    cout << logEntry << endl;
                }
                else
                {
                    cout << "No logical step available." << endl;
                }
                continue;
            }
            // Options 1 & 2 require valid 1-based Row and Column coordinates
            int row = 0, col = 0;

            cout << "Enter row (1-9): ";
            getline(cin, rawInput);
            if (!parseAndValidateInt(rawInput, 1, 9, row, errMsg))
            {
                cout << "Error: " << errMsg << endl;
                continue;
            }
            cout << "Enter column (1-9): ";
            getline(cin, rawInput);
            if (!parseAndValidateInt(rawInput, 1, 9, col, errMsg))
            {
                cout << "Error: " << errMsg << endl;
                continue;
            }
            if (choice == 2)
            {
                erasePlayerCell(board, isGiven, row - 1, col - 1, feedbackMsg);
                cout << feedbackMsg << endl;
            }
            else if (choice == 1)
            {
                int val = 0;
                cout << "Enter a number (1-9): ";
                getline(cin, rawInput);
                if (!parseAndValidateInt(rawInput, 1, 9, val, errMsg))
                {
                    cout << "Error: " << errMsg << endl;
                    continue;
                }
                applyPlayerMove(board, isGiven, row - 1, col - 1, val, moveCount, feedbackMsg);
                cout << feedbackMsg << endl;
            }
        }
        //5. Victory State: board is 100% filled and valid.
        printBoard(board);
        cout << endl
             << "Congratulations " << playerName << "! You solved the Sudoku in " << moveCount << " moves and " << hintCount << " hints" << endl;
        //Ask player if they want to start a new game or exit
        cout<<"Play again? (1 = Yes, 0 = No) ";
        getline(cin, rawInput);
        int againChoice = 0;
        if(!parseAndValidateInt(rawInput, 0, 1, againChoice, errMsg) || againChoice==0)   
        {
            playAgain = false;
        }
    }
    return 0;
}
