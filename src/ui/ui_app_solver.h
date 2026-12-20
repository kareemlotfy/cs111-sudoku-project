#ifndef UI_APP_SOLVER_H
#define UI_APP_SOLVER_H

#include "raylib.h"
#include "ui_theme.h"
#include <string>
#include <vector>

/*
 * File: src/ui/ui_app_solver.h
 * Owner: Ahmed Ismail
 * Layer: Phase 2 raylib UI — Window/Font Lifecycle & Scrollable Step-by-Step Solver Log Panel
 *
 * Dependencies Included:
 *   - "raylib.h"
 *   - "ui_theme.h"
 *   - <string>, <vector>
 *
 * Functions to Declare Here:
 *   1. initAppWindow(width, height, title, fontPath by value, outFont by ref) -> void
 *   2. shutdownAppWindow(font by value) -> void
 *   3. drawSolverLogPanel(panelBounds, const solverLog by ref, scrollOffset by ref, font by value) -> void
 */

void initAppWindow(int width, int height, std::string title, std::string fontPath, Font &outFont);
void shutdownAppWindow(Font font);
void drawSolverLogPanel(Rectangle panelBounds, const std::vector<std::string> &solverLog, float &scrollOffset, Font font);

#endif