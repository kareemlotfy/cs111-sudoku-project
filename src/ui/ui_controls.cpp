#include "ui_controls.h"
#include "ui_layout.h"
#include "../core/board_utils.h"
#include "../core/cell_helpers.h"
#include "../core/rules_and_hints.h"
#include "../core/win_and_input.h"
#include "../core/generator_solver.h"
#include <cmath>

/*
 * File: src/ui/ui_controls.cpp
 * Owner: Omar Mohamed
 * Layer: Phase 2 raylib UI — Implementations
 *
 * Dependencies Included (strictly matching PRD Section 7.2 & 7.3):
 *   - "ui_controls.h" (pulls in "raylib.h", "ui_theme.h", <string>, <vector>)
 *   - "ui_layout.h"                (Mostafa — drawRoundedButton)
 *   - "../core/board_utils.h"      (Abdrahman — isEmptyCountInRange)
 *   - "../core/cell_helpers.h"     (Mostafa)
 *   - "../core/rules_and_hints.h"  (Kareem — applyPlayerMove, erasePlayerCell, provideHint)
 *   - "../core/win_and_input.h"    (Omar — isBoardCompleteAndValid, validatePlayerName, parseAndValidateInt)
 *   - "../core/generator_solver.h" (Ahmed — applyLogicalStep)
 *
 * Functions Implemented Here:
 *   - drawTextInputBox
 *   - drawNumberPadAndActions
 *   - handleStartScreenInput
 *   - handleGameInput
 */

// Helper: computes exact button rectangles for the 3x3 Number Pad (1..9).
static Rectangle getDigitButtonRect(Vector2 panelOrigin, int digit1To9)
{
    int idx = digit1To9 - 1;
    int r = idx / 3;
    int c = idx % 3;
    float btnSize = 56.0f;
    float gap = 10.0f;
    return {
        panelOrigin.x + 18.0f + c * (btnSize + gap),
        panelOrigin.y + 48.0f + r * (btnSize + gap),
        btnSize,
        btnSize
    };
}

// Helper: computes exact button rectangles for the 4 side-panel actions (PRD Section 8):
// 0: Erase, 1: Hint, 2: Next Logical Step, 3: Auto-Solve Steps
static Rectangle getActionButtonRect(Vector2 panelOrigin, int actionIdx)
{
    float btnW = 266.0f;
    float btnH = 40.0f;
    float gapY = 9.0f;
    return {
        panelOrigin.x + 228.0f,
        panelOrigin.y + 48.0f + actionIdx * (btnH + gapY),
        btnW,
        btnH
    };
}

// ===========================================================================
// 1. drawTextInputBox — rounded text box with placeholder and blinking caret.
// ===========================================================================
void drawTextInputBox(Rectangle bounds, std::string text, std::string placeholder, bool isFocused, Font font)
{
    font = getSafeFont(font);

    Color borderColor = isFocused ? COLOR_PRIMARY : COLOR_CARD_BORDER;
    float borderThick = isFocused ? 2.0f : 1.5f;

    DrawRectangleRounded(bounds, 0.22f, 10, COLOR_CARD);
    DrawRectangleRoundedLinesEx(bounds, 0.22f, 10, borderThick, borderColor);

    std::string display = text.empty() ? placeholder : text;
    Color textColor = text.empty() ? COLOR_TEXT_MUTED : COLOR_TEXT;

    Vector2 textSize = MeasureTextEx(font, display.c_str(), FONT_SIZE_BODY, TEXT_SPACING);
    Vector2 pos = { bounds.x + 14.0f, bounds.y + (bounds.height - textSize.y) / 2.0f };
    DrawTextEx(font, display.c_str(), pos, FONT_SIZE_BODY, TEXT_SPACING, textColor);

    // Blinking vertical caret when focused
    if (isFocused && std::fmod(GetTime(), 1.0) < 0.55)
    {
        float caretX = bounds.x + 14.0f;
        if (!text.empty())
        {
            Vector2 typedSize = MeasureTextEx(font, text.c_str(), FONT_SIZE_BODY, TEXT_SPACING);
            caretX += typedSize.x + 2.0f;
        }
        DrawLineEx({ caretX, bounds.y + 10.0f }, { caretX, bounds.y + bounds.height - 10.0f },
                   2.0f, COLOR_PRIMARY);
    }
}

// ===========================================================================
// 2. drawNumberPadAndActions — 3x3 Number Pad + Erase, Hint, Next Step, Auto-Solve
// ===========================================================================
void drawNumberPadAndActions(Vector2 panelOrigin, Vector2 mousePos, Font font)
{
    font = getSafeFont(font);

    Rectangle card = { panelOrigin.x, panelOrigin.y, 512.0f, 260.0f };
    DrawRectangleRounded(card, 0.04f, 12, COLOR_CARD);
    DrawRectangleRoundedLinesEx(card, 0.04f, 12, 1.5f, COLOR_CARD_BORDER);

    DrawTextEx(font, "Number Pad & Actions",
               { panelOrigin.x + 18.0f, panelOrigin.y + 12.0f },
               FONT_SIZE_HEADING, TEXT_SPACING, COLOR_TEXT);

    // 3x3 Number Pad (digits 1..9)
    for (int d = 1; d <= 9; d++)
    {
        Rectangle btn = getDigitButtonRect(panelOrigin, d);
        bool hovered = CheckCollisionPointRec(mousePos, btn);
        drawRoundedButton(btn, std::to_string(d), hovered, false, font);
    }

    // 4 Side-Panel Action Buttons (New Game & Exit live in Top Header Bar per PRD)
    const char *labels[4] = { "Erase", "Hint", "Next Logical Step", "Auto-Solve Steps" };
    for (int i = 0; i < 4; i++)
    {
        Rectangle btn = getActionButtonRect(panelOrigin, i);
        bool hovered = CheckCollisionPointRec(mousePos, btn);
        bool isPrimary = (i == 2 || i == 3);
        drawRoundedButton(btn, labels[i], hovered, isPrimary, font);
    }
}

// ===========================================================================
// 3. handleStartScreenInput — handles Start Screen typing, pills, & Start.
// ===========================================================================
bool handleStartScreenInput(std::string &playerName, std::string &customText,
                            int &selectedDiff, int &activeField,
                            int &emptyTarget, ScreenState &screenState,
                            std::string &errMsg)
{
    Vector2 mouse = GetMousePosition();
    bool leftClick = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    if (leftClick)
    {
        if (CheckCollisionPointRec(mouse, START_NAME_BOX))
        {
            activeField = 0;
        }
        else if (CheckCollisionPointRec(mouse, START_CUSTOM_BOX))
        {
            activeField = 1;
            selectedDiff = DIFF_CUSTOM;
        }

        for (int i = 0; i < 4; i++)
        {
            if (CheckCollisionPointRec(mouse, START_DIFF_PILLS[i]))
            {
                selectedDiff = i;
                if (i == DIFF_CUSTOM) activeField = 1;
                errMsg.clear();
            }
        }
    }

    if (IsKeyPressed(KEY_TAB))
    {
        activeField = (activeField == 0) ? 1 : 0;
        if (activeField == 1) selectedDiff = DIFF_CUSTOM;
    }

    int key = GetCharPressed();
    while (key > 0)
    {
        if (key >= 32 && key <= 126)
        {
            if (activeField == 0 && playerName.size() < 16)
            {
                playerName.push_back((char)key);
                errMsg.clear();
            }
            else if (activeField == 1 && customText.size() < 4)
            {
                customText.push_back((char)key);
                selectedDiff = DIFF_CUSTOM;
                errMsg.clear();
            }
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (activeField == 0 && !playerName.empty())
        {
            playerName.pop_back();
            errMsg.clear();
        }
        else if (activeField == 1 && !customText.empty())
        {
            customText.pop_back();
            errMsg.clear();
        }
    }

    bool startClicked = leftClick && CheckCollisionPointRec(mouse, START_BUTTON);
    bool enterPressed = IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);

    if (startClicked || enterPressed)
    {
        std::string cleanName;
        if (!validatePlayerName(playerName, cleanName, errMsg))
        {
            return false;
        }
        playerName = cleanName;

        if (selectedDiff == DIFF_EASY)        emptyTarget = EMPTY_EASY;
        else if (selectedDiff == DIFF_MEDIUM) emptyTarget = EMPTY_MEDIUM;
        else if (selectedDiff == DIFF_HARD)   emptyTarget = EMPTY_HARD;
        else
        {
            if (!parseAndValidateInt(customText, MIN_EMPTY_CELLS, MAX_EMPTY_CELLS, emptyTarget, errMsg))
            {
                return false;
            }
        }

        if (!isEmptyCountInRange(emptyTarget))
        {
            errMsg = "Empty cells must be between 40 and 64.";
            return false;
        }

        errMsg.clear();
        screenState = PLAYING;
        return true;
    }

    return false;
}

// Helper: places a digit at (selectedRow, selectedCol) and updates timers/toast.
static void tryPlaceDigit(int board[9][9], const bool isGiven[9][9],
                          int selectedRow, int selectedCol, int digit,
                          int &errorRow, int &errorCol, float &errorTimer,
                          int &moveCount, std::string &feedbackMsg, bool &feedbackIsError)
{
    if (!isValidCoordAndValue(selectedRow, selectedCol, digit))
    {
        feedbackMsg = "Select a cell on the board first.";
        feedbackIsError = true;
        return;
    }

    if (applyPlayerMove(board, isGiven, selectedRow, selectedCol, digit, moveCount, feedbackMsg))
    {
        feedbackIsError = false;
        errorRow = -1;
        errorCol = -1;
        errorTimer = 0.0f;
    }
    else
    {
        feedbackIsError = true;
        errorRow = selectedRow;
        errorCol = selectedCol;
        errorTimer = 0.8f;
    }
}

// Helper: erases the selected cell's digit.
static void tryEraseSelectedCell(int board[9][9], const bool isGiven[9][9],
                                 int selectedRow, int selectedCol,
                                 std::string &feedbackMsg, bool &feedbackIsError)
{
    if (selectedRow < 0 || selectedCol < 0)
    {
        feedbackMsg = "Select a cell to erase.";
        feedbackIsError = true;
        return;
    }
    feedbackIsError = !erasePlayerCell(board, isGiven, selectedRow, selectedCol, feedbackMsg);
}

// Helper: runs one logical solver step via applyLogicalStep (stepCount passed by ref).
static bool runOneLogicalStep(int board[9][9], int &stepCount,
                              int &hintRow, int &hintCol, float &hintTimer,
                              std::vector<std::string> &solverLog, float &logScrollOffset,
                              std::string &feedbackMsg, bool &feedbackIsError)
{
    int sR = -1, sC = -1;
    std::string logEntry;
    if (applyLogicalStep(board, stepCount, logEntry, sR, sC))
    {
        hintRow = sR;
        hintCol = sC;
        hintTimer = 1.2f;
        feedbackMsg = "Step " + std::to_string(stepCount) + ": placed at (" +
                      std::to_string(sR + 1) + ", " + std::to_string(sC + 1) + ").";
        solverLog.push_back(logEntry);
        logScrollOffset = 1e9f; // Auto-scroll to latest step
        feedbackIsError = false;
        return true;
    }

    feedbackMsg = logEntry;
    feedbackIsError = !isBoardCompleteAndValid(board);
    return false;
}

// ===========================================================================
// 4. handleGameInput — handles gameplay, header buttons, modals, & solver.
// ===========================================================================
void handleGameInput(int board[9][9], const int solution[9][9], const bool isGiven[9][9],
                     int &selectedRow, int &selectedCol,
                     int &errorRow, int &errorCol,
                     int &hintRow, int &hintCol,
                     float &errorTimer, float &hintTimer,
                     int &moveCount, int &hintCount, int &stepCount,
                     std::string &feedbackMsg, bool &feedbackIsError,
                     std::vector<std::string> &solverLog, float &logScrollOffset,
                     bool &autoSolving, float &autoSolveTimer,
                     ScreenState &screenState, bool &shouldExitApp,
                     Vector2 panelOrigin)
{
    float dt = GetFrameTime();
    Vector2 mouse = GetMousePosition();

    // Update flash highlight timers
    if (errorTimer > 0.0f)
    {
        errorTimer -= dt;
        if (errorTimer <= 0.0f) { errorRow = -1; errorCol = -1; }
    }
    if (hintTimer > 0.0f)
    {
        hintTimer -= dt;
        if (hintTimer <= 0.0f) { hintRow = -1; hintCol = -1; }
    }

    // Handle Victory / Confirm-Exit modals first so background clicks are blocked
    if (screenState == VICTORY)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointRec(mouse, MODAL_VICTORY_PLAY_AGAIN))
            {
                screenState = START;
            }
            else if (CheckCollisionPointRec(mouse, MODAL_VICTORY_EXIT))
            {
                // Per PRD Section 6.3 flow diagram: Victory Exit -> Exit Confirmation Modal
                screenState = CONFIRM_EXIT;
            }
        }
        return;
    }

    if (screenState == CONFIRM_EXIT)
    {
        if (IsKeyPressed(KEY_ESCAPE))
        {
            screenState = isBoardCompleteAndValid(board) ? VICTORY : PLAYING;
            return;
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointRec(mouse, MODAL_EXIT_CANCEL))
            {
                screenState = isBoardCompleteAndValid(board) ? VICTORY : PLAYING;
            }
            else if (CheckCollisionPointRec(mouse, MODAL_EXIT_CONFIRM))
            {
                shouldExitApp = true;
            }
        }
        return;
    }

    // ESC opens exit confirmation modal
    if (IsKeyPressed(KEY_ESCAPE))
    {
        autoSolving = false;
        screenState = CONFIRM_EXIT;
        return;
    }

    // Auto-Solve step ticker (readable ~0.30s pace per PRD BR-3)
    if (autoSolving)
    {
        autoSolveTimer += dt;
        if (autoSolveTimer >= 0.30f)
        {
            autoSolveTimer = 0.0f;
            if (!runOneLogicalStep(board, stepCount, hintRow, hintCol, hintTimer,
                                   solverLog, logScrollOffset, feedbackMsg, feedbackIsError))
            {
                autoSolving = false;
            }
        }
    }

    // Mouse clicks on Top Header Bar, 9x9 grid, and Side Panel controls
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        // Header New Game & Exit buttons
        if (CheckCollisionPointRec(mouse, HEADER_NEW_GAME_BTN))
        {
            autoSolving = false;
            screenState = START;
            return;
        }
        if (CheckCollisionPointRec(mouse, HEADER_EXIT_BTN))
        {
            autoSolving = false;
            screenState = CONFIRM_EXIT;
            return;
        }

        // 9x9 Board cell selection (clamped to 0..8)
        Rectangle gridRect = { (float)GRID_X, (float)GRID_Y, 9.0f * CELL_SIZE, 9.0f * CELL_SIZE };
        if (CheckCollisionPointRec(mouse, gridRect))
        {
            int c = (int)((mouse.x - GRID_X) / CELL_SIZE);
            int r = (int)((mouse.y - GRID_Y) / CELL_SIZE);
            if (c >= 0 && c < 9 && r >= 0 && r < 9)
            {
                selectedCol = c;
                selectedRow = r;
            }
        }

        // Number pad 1..9
        for (int d = 1; d <= 9; d++)
        {
            if (CheckCollisionPointRec(mouse, getDigitButtonRect(panelOrigin, d)))
            {
                autoSolving = false;
                tryPlaceDigit(board, isGiven, selectedRow, selectedCol, d,
                              errorRow, errorCol, errorTimer, moveCount, feedbackMsg, feedbackIsError);
            }
        }

        // Action 0: Erase
        if (CheckCollisionPointRec(mouse, getActionButtonRect(panelOrigin, 0)))
        {
            autoSolving = false;
            tryEraseSelectedCell(board, isGiven, selectedRow, selectedCol, feedbackMsg, feedbackIsError);
        }
        // Action 1: Hint (highlights placed hint green, or blocking wrong player cell red per PRD BR-2)
        else if (CheckCollisionPointRec(mouse, getActionButtonRect(panelOrigin, 1)))
        {
            autoSolving = false;
            int hR = -1, hC = -1, hV = 0;
            if (provideHint(board, solution, isGiven, hintCount, hR, hC, hV, feedbackMsg))
            {
                hintRow = hR;
                hintCol = hC;
                hintTimer = 1.5f;
                feedbackIsError = false;
            }
            else
            {
                feedbackIsError = true;
                if (hR >= 0 && hC >= 0)
                {
                    errorRow = hR;
                    errorCol = hC;
                    errorTimer = 1.5f;
                }
            }
        }
        // Action 2: Next Logical Step
        else if (CheckCollisionPointRec(mouse, getActionButtonRect(panelOrigin, 2)))
        {
            autoSolving = false;
            runOneLogicalStep(board, stepCount, hintRow, hintCol, hintTimer,
                              solverLog, logScrollOffset, feedbackMsg, feedbackIsError);
        }
        // Action 3: Auto-Solve Steps
        else if (CheckCollisionPointRec(mouse, getActionButtonRect(panelOrigin, 3)))
        {
            autoSolving = !autoSolving;
            autoSolveTimer = 0.30f; // Trigger first step immediately
        }
    }

    // Keyboard navigation with arrow keys
    if (selectedRow >= 0 && selectedCol >= 0)
    {
        if (IsKeyPressed(KEY_UP)    && selectedRow > 0) selectedRow--;
        if (IsKeyPressed(KEY_DOWN)  && selectedRow < 8) selectedRow++;
        if (IsKeyPressed(KEY_LEFT)  && selectedCol > 0) selectedCol--;
        if (IsKeyPressed(KEY_RIGHT) && selectedCol < 8) selectedCol++;
    }

    // Keyboard erase (Backspace, Delete, or 0)
    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_DELETE) || IsKeyPressed(KEY_ZERO) || IsKeyPressed(KEY_KP_0))
    {
        autoSolving = false;
        if (selectedRow >= 0 && selectedCol >= 0)
        {
            tryEraseSelectedCell(board, isGiven, selectedRow, selectedCol, feedbackMsg, feedbackIsError);
        }
    }

    // Keyboard character input for digits 1-9 (rejects letters/symbols with clear toast per PRD 6.2)
    int ch = GetCharPressed();
    while (ch > 0)
    {
        if (ch >= '1' && ch <= '9')
        {
            autoSolving = false;
            tryPlaceDigit(board, isGiven, selectedRow, selectedCol, ch - '0',
                          errorRow, errorCol, errorTimer, moveCount, feedbackMsg, feedbackIsError);
        }
        else if (ch != '0')
        {
            feedbackMsg = "Invalid key: please enter a digit from 1 to 9.";
            feedbackIsError = true;
        }
        ch = GetCharPressed();
    }

    // Check victory condition after any move/hint/solver step
    if (isBoardCompleteAndValid(board))
    {
        autoSolving = false;
        screenState = VICTORY;
    }
}
