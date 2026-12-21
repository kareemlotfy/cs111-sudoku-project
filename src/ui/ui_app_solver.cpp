#include "ui_app_solver.h"

/*
 * File: src/ui/ui_app_solver.cpp
 * Owner: Ahmed Ismail
 * Layer: Phase 2 raylib UI — Implementations
 *
 * Dependencies Included:
 *   - "ui_app_solver.h" (pulls in "raylib.h", "ui_theme.h", <string>, <vector>)
 *
 * Dependency Functions Called:
 *   - From raylib.h:
 *       * SetConfigFlags, InitWindow, SetTargetFPS, SetExitKey, LoadFontEx,
 *         SetTextureFilter, UnloadFont, CloseWindow, BeginScissorMode,
 *         EndScissorMode, GetMouseWheelMove, DrawRectangleRounded,
 *         DrawRectangleRoundedLinesEx, DrawTextEx, MeasureTextEx
 *
 * Functions Implemented Here:
 *   - initAppWindow, shutdownAppWindow, drawSolverLogPanel
 */

// ===========================================================================
// 1. initAppWindow — initializes the raylib window, FPS cap, and UI font.
// ===========================================================================
void initAppWindow(int width, int height, std::string title, std::string fontPath, Font &outFont)
{
    // Enable anti-aliased edges (MSAA 4x) and high-DPI scaling if supported.
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(width, height, title.c_str());
    SetTargetFPS(60);

    // Disable raylib's default ESC-to-close so ESC can open our Exit modal instead.
    SetExitKey(KEY_NULL);

    // Try the requested project font first; fall back to Segoe UI on Windows,
    // or raylib's built-in font if neither file exists.
    outFont = {};
    if (!fontPath.empty() && FileExists(fontPath.c_str()))
    {
        outFont = LoadFontEx(fontPath.c_str(), 44, nullptr, 0);
    }
    else if (FileExists("C:/Windows/Fonts/segoeui.ttf"))
    {
        outFont = LoadFontEx("C:/Windows/Fonts/segoeui.ttf", 44, nullptr, 0);
    }

    if (outFont.texture.id != 0)
    {
        // Bilinear filtering keeps scaled text smooth at any font size.
        SetTextureFilter(outFont.texture, TEXTURE_FILTER_BILINEAR);
    }
    else
    {
        outFont = GetFontDefault();
    }
}

// ===========================================================================
// 2. shutdownAppWindow — unloads custom font (if loaded) and closes window.
// ===========================================================================
void shutdownAppWindow(Font font)
{
    // Never unload raylib's built-in default font; only unload custom-loaded fonts.
    if (font.texture.id != 0 && font.texture.id != GetFontDefault().texture.id)
    {
        UnloadFont(font);
    }
    CloseWindow();
}

// ===========================================================================
// 3. drawSolverLogPanel — scrollable card showing step-by-step solver reasons.
// ===========================================================================
void drawSolverLogPanel(Rectangle panelBounds, const std::vector<std::string> &solverLog,
                        float &scrollOffset, Font font)
{
    font = getSafeFont(font);

    // Draw the card background and border.
    DrawRectangleRounded(panelBounds, 0.04f, 12, COLOR_CARD);
    DrawRectangleRoundedLinesEx(panelBounds, 0.04f, 12, 1.5f, COLOR_CARD_BORDER);

    // Header title inside the card.
    float headerH = 40.0f;
    DrawTextEx(font, "Step-by-Step Solver Log",
               { panelBounds.x + 16.0f, panelBounds.y + 12.0f },
               FONT_SIZE_HEADING, TEXT_SPACING, COLOR_TEXT);

    // Thin divider line separating the title from the scrollable log area.
    DrawLineEx({ panelBounds.x + 14.0f, panelBounds.y + headerH },
               { panelBounds.x + panelBounds.width - 14.0f, panelBounds.y + headerH },
               1.0f, COLOR_CARD_BORDER);

    // Define the inner viewport where log lines are clipped and scrolled.
    Rectangle viewArea = {
        panelBounds.x + 14.0f,
        panelBounds.y + headerH + 6.0f,
        panelBounds.width - 28.0f,
        panelBounds.height - headerH - 16.0f
    };

    const float lineHeight = 24.0f;
    float contentHeight = (float)solverLog.size() * lineHeight;
    float maxScroll = contentHeight - viewArea.height;
    if (maxScroll < 0.0f) maxScroll = 0.0f;

    // Scroll with mouse wheel only when the cursor is hovering over the panel.
    Vector2 mouse = GetMousePosition();
    if (CheckCollisionPointRec(mouse, panelBounds))
    {
        float wheel = GetMouseWheelMove();
        scrollOffset -= wheel * 28.0f;
    }

    // Clamp scrollOffset so the list never scrolls past the top or bottom.
    if (scrollOffset < 0.0f) scrollOffset = 0.0f;
    if (scrollOffset > maxScroll) scrollOffset = maxScroll;

    // Clip drawing strictly to viewArea so overflowing lines stay inside the card.
    BeginScissorMode((int)viewArea.x, (int)viewArea.y, (int)viewArea.width, (int)viewArea.height);

    if (solverLog.empty())
    {
        DrawTextEx(font, "Click 'Next Step' or 'Auto-Solve' to log logical deductions.",
                   { viewArea.x + 2.0f, viewArea.y + 8.0f },
                   FONT_SIZE_SMALL, TEXT_SPACING, COLOR_TEXT_MUTED);
    }
    else
    {
        for (size_t i = 0; i < solverLog.size(); i++)
        {
            float y = viewArea.y + (float)i * lineHeight - scrollOffset;
            // Skip lines completely outside the visible scissor rectangle.
            if (y + lineHeight < viewArea.y || y > viewArea.y + viewArea.height) continue;

            // Alternate subtle row tint for readability.
            if (i % 2 == 1)
            {
                DrawRectangle((int)viewArea.x, (int)y, (int)viewArea.width, (int)lineHeight,
                              ColorAlpha(COLOR_BACKGROUND, 0.55f));
            }
            float lineFontSize = FONT_SIZE_SMALL;
            Vector2 lineSize = MeasureTextEx(font, solverLog[i].c_str(), lineFontSize, TEXT_SPACING);
            if (lineSize.x > viewArea.width - 12.0f && lineSize.x > 0.0f)
            {
                lineFontSize *= (viewArea.width - 12.0f) / lineSize.x;
                if (lineFontSize < 11.5f) lineFontSize = 11.5f;
            }
            DrawTextEx(font, solverLog[i].c_str(),
                       { viewArea.x + 6.0f, y + (lineHeight - lineFontSize) / 2.0f },
                       lineFontSize, TEXT_SPACING, COLOR_TEXT);
        }
    }

    EndScissorMode();
}
