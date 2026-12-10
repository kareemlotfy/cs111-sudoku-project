# Complete `raylib` Learning & Reference Guide (C / C++)

> [!NOTE]
> This guide explains **how `raylib` works**, **how to set it up**, and **every `raylib` function you need** to build a modern desktop GUI in C++—written specifically for CS111 students (beginners and intermediate alike). It contains **no Sudoku project code**; it is a pure library manual and reference.

---

## 1. How `raylib` Works (The 4-Step Mental Model)

Unlike console programs that pause and wait for `cin`, a `raylib` app runs a **60-times-per-second loop** (called the **Game Loop**). Every single frame (~16 milliseconds), your program:
1. **Reads Input** (Did the user click the mouse? Press a key? Type a character?)
2. **Updates State** (Update variables, timers, selected items, or call your Core Engine functions)
3. **Draws the Entire Screen Fresh** (Clear the background and redraw every panel, grid, and button from scratch)

### The 4 Lifecycle Stages

```mermaid
flowchart LR
    A["1. Initialize Window & FPS\n(InitWindow, SetTargetFPS)"] --> B["2. Load Assets Once\n(LoadFontEx, SetTextureFilter)"]
    B --> C["3. Main Loop\nwhile (!WindowShouldClose())\nUpdate Input -> BeginDrawing -> Draw -> EndDrawing"]
    C --> D["4. Unload & Close\n(UnloadFont, CloseWindow)"]
```

### Coordinate System
- **Origin `(0, 0)`** is the **top-left corner** of the window.
- **`X` increases to the right** (`0` → `screenWidth`).
- **`Y` increases downward** (`0` → `screenHeight`).
- All positions and sizes are measured in **pixels** (`int` or `float`).

---

## 2. Setting Up & Compiling `raylib` on Windows

Because `raylib` has **zero external dependencies**, installation is straightforward:

1. **Download `raylib`:** Grab the official Windows release from `raylib.com` or GitHub (`raysan5/raylib` releases — precompiled binaries exist for both **MinGW/GCC** and **Visual Studio MSVC**), or install via `vcpkg` (`vcpkg install raylib`).
2. **Include the header:** Add `#include "raylib.h"` in your UI `.cpp` file(s). *(Keep your Core Engine files free of `raylib.h`!)*
3. **Link the required Windows libraries:**
   - **MinGW / GCC / Code::Blocks / VS Code:** Link in this order:
     `-lraylib -lopengl32 -lgdi32 -lwinmm`
   - **Visual Studio (MSVC):** Add `raylib`'s `include` folder to *Additional Include Directories*, `lib` folder to *Additional Library Directories*, and add `raylib.lib; winmm.lib; opengl32.lib; gdi32.lib` to *Additional Dependencies*.
4. **Asset Working Directory:** Place your `.ttf` font file (e.g., `Inter-Regular.ttf`) in an `assets/` folder next to your compiled `.exe` so `LoadFontEx("assets/Inter-Regular.ttf", ...)` always finds it.

---

## 3. Core `raylib` Data Types (Built-In Structs)

You will pass these 5 lightweight structs into almost every `raylib` function:

| Type | Fields | Plain-English Meaning |
| :--- | :--- | :--- |
| **`Color`** | `{ unsigned char r, g, b, a }` (`0–255` each) | RGBA color (`a = 255` is fully opaque, `a = 0` is invisible). Example: `{ 15, 23, 42, 255 }` for deep slate. |
| **`Vector2`** | `{ float x, y }` | A 2D point on screen (used for mouse position, text position, and line endpoints). |
| **`Rectangle`** | `{ float x, y, width, height }` | A box defined by its top-left corner `(x, y)` and size `(width, height)`. Used for buttons, cards, cells, and mouse hit-testing! |
| **`Font`** | *(internal handle + glyph data)* | A loaded `.ttf` font used with `DrawTextEx` and `MeasureTextEx`. |
| **`Texture2D`** | `{ id, width, height, ... }` | A loaded image (`.png`/`.jpg`) if you ever draw icons or logos. |

---

## 4. Complete Categorized `raylib` Function Reference

### A. Window, Lifecycle & Timing

| Function | Parameters | Returns | How & When to Use It |
| :--- | :--- | :--- | :--- |
| `InitWindow(width, height, title)` | `int width`, `int height`, `const char* title` | `void` | Opens the OS window. Call **once** at the very start of `main()`. |
| `CloseWindow()` | none | `void` | Destroys the window and frees graphics context. Call **once** right before `main()` returns. |
| `WindowShouldClose()` | none | `bool` | Returns `true` when the user clicks the window's `X` button (or presses `ESC`, unless disabled). Controls your main `while` loop. |
| `SetConfigFlags(flags)` | `unsigned int flags` | `void` | Call **before** `InitWindow`. Use `FLAG_MSAA_4X_HINT` (smoother rounded edges!) and optionally `FLAG_WINDOW_RESIZABLE`. |
| `SetTargetFPS(fps)` | `int fps` | `void` | Caps frame rate (use `60`). Keeps CPU usage low and animations smooth. |
| `SetExitKey(key)` | `int key` | `void` | By default `ESC` closes the window immediately. Pass `KEY_NULL` (`0`) so `ESC` won't quit without showing your Exit Confirmation Modal! |
| `GetFrameTime()` | none | `float` | Time in seconds since the last frame (~`0.0167f` at 60 FPS). **Use this for all timers/animations** (never use `Sleep()`!). |
| `GetTime()` | none | `double` | Total elapsed seconds since `InitWindow()` was called. |
| `GetScreenWidth()` / `GetScreenHeight()` | none | `int` | Current window width/height in pixels. Useful for centering modals. |

---

### B. Frame Drawing & Clipping Control

| Function | Parameters | Returns | How & When to Use It |
| :--- | :--- | :--- | :--- |
| `BeginDrawing()` | none | `void` | Signals the start of a new frame. Every `Draw*` call must happen **between** `BeginDrawing()` and `EndDrawing()`. |
| `EndDrawing()` | none | `void` | Finishes the frame and presents it on screen (double-buffering). |
| `ClearBackground(color)` | `Color color` | `void` | Fills the entire window with a solid background color at the start of every frame so old frames don't smear. |
| `BeginScissorMode(x, y, w, h)` | `int x, y, width, height` | `void` | Clips all drawing strictly inside the given rectangle. **Essential for scrollable panels** (so long text logs don't overflow their card!). |
| `EndScissorMode()` | none | `void` | Turns clipping off after finishing the scrollable panel. |

---

### C. Colors & Transparency Helpers

| Function | Parameters | Returns | How & When to Use It |
| :--- | :--- | :--- | :--- |
| `ColorAlpha(color, alpha)` | `Color color`, `float alpha` (`0.0f`–`1.0f`) | `Color` | Returns the same color with adjusted transparency. Great for **dimmed modal backdrops** (`ColorAlpha(BLACK, 0.55f)`) and soft row/column highlights! |
| `Fade(color, alpha)` | `Color color`, `float alpha` (`0.0f`–`1.0f`) | `Color` | Alias for `ColorAlpha`. |
| `ColorBrightness(color, factor)` | `Color color`, `float factor` (`-1.0f`–`1.0f`) | `Color` | Lightens (`> 0`) or darkens (`< 0`) a color dynamically—super handy for automatic **button hover tints**! |
| `GetColor(hexValue)` | `unsigned int hexValue` | `Color` | Converts a `0xRRGGBBAA` hex literal (e.g., `0x38BDF8FF`) into a `Color` struct. |

*Built-in color constants also exist (`WHITE`, `RAYWHITE`, `LIGHTGRAY`, `DARKGRAY`, `BLACK`, `RED`, `GREEN`, `BLUE`, `BLANK`), though custom modern `{r, g, b, 255}` palettes look much cleaner.*

---

### D. 2D Shapes & Modern UI Primitives

| Function | Parameters | Returns | How & When to Use It |
| :--- | :--- | :--- | :--- |
| `DrawRectangle(x, y, w, h, color)` | `int x, y, w, h`, `Color color` | `void` | Draws a filled sharp-cornered rectangle (ideal for flat grid cells). |
| `DrawRectangleRec(rec, color)` | `Rectangle rec`, `Color color` | `void` | Same as above, but accepts a `Rectangle` struct (matches `CheckCollisionPointRec` cleanly!). |
| `DrawRectangleLines(x, y, w, h, color)` | `int x, y, w, h`, `Color color` | `void` | Draws a 1px outline around a rectangle. |
| `DrawRectangleLinesEx(rec, lineThick, color)` | `Rectangle rec`, `float lineThick`, `Color color` | `void` | Draws a **thick border** (e.g., `3.0f` px) around a rectangle—ideal for selected-cell highlights and outer borders! |
| `DrawRectangleRounded(rec, roundness, segments, color)` | `Rectangle rec`, `float roundness` (`0.0f`–`1.0f`), `int segments` (e.g. `12`), `Color color` | `void` | **Key function for modern 2026 UI!** Draws sleek rounded cards, pill buttons, modals, and text boxes. |
| `DrawRectangleRoundedLinesEx(rec, roundness, segments, lineThick, color)` | `Rectangle rec`, `float roundness`, `int segments`, `float lineThick`, `Color color` | `void` | Draws a crisp rounded border around a card, active input box, or outline button. |
| `DrawLine(x1, y1, x2, y2, color)` | `int x1, y1, x2, y2`, `Color color` | `void` | Draws a 1px straight line (good for thin inner dividers). |
| `DrawLineEx(startPos, endPos, thick, color)` | `Vector2 startPos`, `Vector2 endPos`, `float thick`, `Color color` | `void` | Draws a line with **custom thickness** (e.g., `3.0f` px for thick subgrid dividers). |
| `DrawCircle(cx, cy, radius, color)` | `int cx, cy`, `float radius`, `Color color` | `void` | Draws a filled circle (useful for status dots or legend badges). |

---

### E. Typography & Modern Fonts (`.ttf`)

> [!TIP]
> Never rely on `DrawText()`'s built-in pixel font for a modern UI. Always load a `.ttf` font with `LoadFontEx`, apply `SetTextureFilter(..., TEXTURE_FILTER_BILINEAR)`, and draw with `DrawTextEx()`.

| Function | Parameters | Returns | How & When to Use It |
| :--- | :--- | :--- | :--- |
| `LoadFontEx(fileName, fontSize, codepoints, count)` | `const char* fileName`, `int fontSize`, `int* codepoints` (`NULL`), `int count` (`0`) | `Font` | Loads a `.ttf` font at high resolution (e.g., `fontSize = 48` or `64` so it looks crisp at all sizes). Call **once** after `InitWindow()`. |
| `SetTextureFilter(font.texture, filter)` | `Texture2D texture`, `int filter` | `void` | Pass `TEXTURE_FILTER_BILINEAR` right after `LoadFontEx` to make letters smooth instead of pixelated. |
| `UnloadFont(font)` | `Font font` | `void` | Frees GPU font memory. Call **once** right before `CloseWindow()`. |
| `DrawTextEx(font, text, pos, fontSize, spacing, tint)` | `Font font`, `const char* text`, `Vector2 pos`, `float fontSize`, `float spacing`, `Color tint` | `void` | Draws crisp custom-font text at `pos`. (For `std::string s`, pass `s.c_str()`.) |
| `MeasureTextEx(font, text, fontSize, spacing)` | `Font font`, `const char* text`, `float fontSize`, `float spacing` | `Vector2` | Returns `{ width, height }` in pixels of the rendered string. **Essential for perfectly centering text** inside buttons and grid cells! |
| `DrawText(text, x, y, fontSize, color)` | `const char* text`, `int x, y, fontSize`, `Color color` | `void` | Quick fallback using the default pixel font (useful for temporary debug labels). |

---

### F. Mouse Input & Hit-Testing (Buttons, Cells & Scrolling)

| Function | Parameters | Returns | How & When to Use It |
| :--- | :--- | :--- | :--- |
| `GetMousePosition()` | none | `Vector2` | Returns current mouse `{ x, y }` inside the window. |
| `GetMouseX()` / `GetMouseY()` | none | `int` | Returns mouse X or Y individually. |
| `CheckCollisionPointRec(point, rec)` | `Vector2 point`, `Rectangle rec` | `bool` | Returns `true` if `point` (usually `GetMousePosition()`) is inside `rec`. **This is how you detect button hover and clicks!** |
| `IsMouseButtonPressed(button)` | `int button` (e.g., `MOUSE_BUTTON_LEFT`) | `bool` | Returns `true` **only on the single frame** the button is clicked down. Use this for clicking buttons and selecting cells! |
| `IsMouseButtonDown(button)` | `int button` | `bool` | Returns `true` **every frame** while held down (use for dragging, not single clicks). |
| `IsMouseButtonReleased(button)` | `int button` | `bool` | Returns `true` on the single frame the button is let go. |
| `GetMouseWheelMove()` | none | `float` | Returns positive (scroll up), negative (scroll down), or `0` (idle). Use this to scroll long log panels! |
| `SetMouseCursor(cursor)` | `int cursor` | `void` | Changes the cursor icon—e.g., `MOUSE_CURSOR_POINTING_HAND` over clickable buttons, `MOUSE_CURSOR_IBEAM` over text boxes, `MOUSE_CURSOR_DEFAULT` elsewhere. |

---

### G. Keyboard & Text-Box Input

> [!IMPORTANT]
> Know the difference between **`IsKeyPressed`** and **`GetCharPressed`**:
> - Use **`IsKeyPressed(KEY_...)`** for **actions & navigation** (`KEY_UP`, `KEY_DOWN`, `KEY_LEFT`, `KEY_RIGHT`, `KEY_ENTER`, `KEY_BACKSPACE`, `KEY_DELETE`, `KEY_ESCAPE`).
> - Use **`GetCharPressed()`** for **typing text** into a text input box (it automatically handles Shift, uppercase/lowercase letters, digits, and multiple characters typed in one frame!).

| Function | Parameters | Returns | How & When to Use It |
| :--- | :--- | :--- | :--- |
| `IsKeyPressed(key)` | `int key` (e.g., `KEY_ONE`, `KEY_BACKSPACE`, `KEY_UP`) | `bool` | Returns `true` **once** when the key is pressed. Ideal for hotkeys, arrow navigation, Enter, and digit shortcuts (`KEY_ONE`..`KEY_NINE` and `KEY_KP_1`..`KEY_KP_9`). |
| `IsKeyPressedRepeat(key)` | `int key` | `bool` | Returns `true` repeatedly if the user holds a key (great for holding `KEY_BACKSPACE` in a text box!). |
| `IsKeyDown(key)` | `int key` | `bool` | Returns `true` every single frame while held down. |
| `GetCharPressed()` | none | `int` (Unicode/ASCII char, or `0` when queue empty) | Call in a `while (int ch = GetCharPressed())` loop each frame to read every typed character cleanly into a `std::string` (check `ch >= 32 && ch <= 125` for printable ASCII). |
| `GetKeyPressed()` | none | `int` (key code, or `0` when queue empty) | Returns the next physical key pressed in the queue. Useful if you want to detect *any* invalid key press to show an error message. |

---

### H. Optional Polish (Images & Sound Effects)

| Function | Parameters | Returns | How & When to Use It |
| :--- | :--- | :--- | :--- |
| `LoadTexture(fileName)` / `UnloadTexture(tex)` | `const char*` / `Texture2D` | `Texture2D` / `void` | Load/free a `.png` icon or logo once at startup/shutdown. |
| `DrawTexture(tex, x, y, tint)` | `Texture2D`, `int x, y`, `Color` (`WHITE` for original colors) | `void` | Draws a loaded image. |
| `InitAudioDevice()` / `CloseAudioDevice()` | none | `void` | Starts/stops audio if you want subtle click or victory chimes. |
| `LoadSound(fileName)` / `PlaySound(sound)` / `UnloadSound(sound)` | `const char*` / `Sound` | `Sound` / `void` | Loads and plays short `.wav`/`.ogg` sound effects. |

---

## 5. Essential Modern GUI Patterns (Conceptual Blueprints)

These 5 simple patterns are all you need to build a commercial-looking desktop app in `raylib`:

1. **Perfectly Centering Text Inside Any Box or Button:**
   - Call `MeasureTextEx(font, label, fontSize, spacing)` to get `{ textW, textH }`.
   - Compute:
     - `textX = box.x + (box.width - textW) / 2.0f`
     - `textY = box.y + (box.height - textH) / 2.0f`
   - Call `DrawTextEx(font, label, { textX, textY }, fontSize, spacing, textColor)`.

2. **Reusable Modern Rounded Button:**
   - Define the button's `Rectangle bounds`.
   - Check `hovered = CheckCollisionPointRec(GetMousePosition(), bounds)`.
   - Check `clicked = hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)`.
   - Pick fill color: base color normally, or `ColorBrightness(baseColor, 0.12f)` when `hovered`.
   - Draw `DrawRectangleRounded(bounds, 0.25f, 12, fillColor)` + centered text.

3. **Mapping a Mouse Click to a 2D Grid `(row, col)`:**
   - Suppose your grid starts at `(gridX, gridY)` and each square has size `cellSize`:
   - First check if `CheckCollisionPointRec(mousePos, gridBounds)` is `true`.
   - Then:
     - `col = (int)((mousePos.x - gridX) / cellSize)`
     - `row = (int)((mousePos.y - gridY) / cellSize)`
   - Always clamp/verify `0 <= row < rows` and `0 <= col < cols` before indexing your 2D array!

4. **Validated Text Input Box (Name / Custom Number):**
   - Track a `bool isFocused` flag (set `true` when clicked inside the box, `false` when clicked outside).
   - While `isFocused`:
     - Loop `GetCharPressed()` to append valid printable characters (up to a max length, e.g., 24 chars).
     - If `IsKeyPressed(KEY_BACKSPACE)` or `IsKeyPressedRepeat(KEY_BACKSPACE)` and the string isn't empty, pop the last character.
   - Draw a rounded rectangle with a highlighted border when `isFocused` (and a subtle blinking cursor using `((int)(GetTime() * 2) % 2 == 0)`).

5. **Non-Blocking Timers (Error Flash / Auto-Step Animation):**
   - **Never call `Sleep()` or `this_thread::sleep_for()`** — that freezes the entire window and makes Windows say *"Not Responding"*!
   - Instead, keep a `float timer = 0.0f` variable:
     - When an error happens, set `errorTimer = 0.6f`. Each frame, if `errorTimer > 0`, subtract `GetFrameTime()` and draw the red highlight while `errorTimer > 0`.
     - For periodic auto-stepping, add `GetFrameTime()` to `stepTimer`; whenever `stepTimer >= 0.35f`, reset `stepTimer = 0.0f` and trigger one step!

---

## 6. Common Beginner Mistakes (Avoid These!)

| Mistake | What Goes Wrong | The Fix |
| :--- | :--- | :--- |
| Loading fonts/textures **inside** the `while` loop | Leaks gigabytes of RAM and drops to 2 FPS | Always call `LoadFontEx` **once before** the `while` loop and `UnloadFont` **once after**. |
| Using `IsKeyDown` / `IsMouseButtonDown` for clicks | One tap registers 15 times in a quarter-second | Use `IsKeyPressed` and `IsMouseButtonPressed` for discrete clicks and key presses. |
| Calling `Draw*` outside `BeginDrawing()` / `EndDrawing()` | Nothing appears or the app crashes | Keep **all** drawing strictly between `BeginDrawing()` and `EndDrawing()`. |
| Using `Sleep()` for animations or delays | Window freezes, stops responding to mouse/close | Use `GetFrameTime()` countdown/accumulator timers. |
| Leaving `ESC` as the default exit key | Pressing `ESC` instantly kills the app without confirmation | Call `SetExitKey(KEY_NULL)` right after `InitWindow()`, then handle `KEY_ESCAPE` yourself to open your Exit Confirmation Modal. |
| Putting `cin` / `cout` inside game logic | Blocks the GUI window waiting for terminal input | Keep Core Engine functions pure (parameters & return values only) so the GUI handles all input/output. |
