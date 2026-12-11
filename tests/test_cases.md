# QA Test Cases (Minimum 10 Required for Report — Section E)
Owner: Abdrahman Abukhalil

| # | Category | Input / Action | Expected Output | Actual Output | Pass/Fail |
| :---: | :--- | :--- | :--- | :--- | :---: |
| 1 | Normal | Valid player name + Easy/Medium/Hard + Start | Game opens with player name, stats, and 40–81 empty cells | | |
| 2 | Normal | Select empty cell + enter valid digit 1–9 | Digit placed in player style; empty count -1; move count +1 | | |
| 3 | Normal | Overwrite previously player-entered cell with new valid digit | Cell updates cleanly with no false self-conflict | | |
| 4 | Invalid Input (1) | Blank or whitespace-only player name | Rejected with inline error message; game does not start | | |
| 5 | Invalid Input (2) | Non-numeric / symbol / out-of-range custom count (bc, -5, 15, 90) | Rejected with 40–81 range message; no crash | | |
| 6 | Invalid Input (3) | Pressing letters/symbols (k, @) with a cell selected | Rejected with clear error toast; cell unchanged | | |
| 7 | Invalid Input (4) | Placing a digit conflicting with row, column, or 3x3 box | Rejected; red flash; toast names exact row/col/box conflict | | |
| 8 | Invalid Input (5) | Attempting to edit or erase a Given (starting) cell | Blocked with fixed-clue protection message | | |
| 9 | Edge Case (1) | Re-entering same valid digit in player cell OR erasing player cell | Handled cleanly without self-conflict or crash | | |
| 10 | Edge Case (2) | Filling the 81st (final) valid cell | Full-board validity passes; Victory Modal shown with stats | | |
| 11 | Bonus (Hint) | Requesting Hint (clean board + after a locally-valid wrong move) | Safe digit suggested or alerts player to blocking earlier move | | |
| 12 | Challenge (Solver) | Running Next Step / Auto-Solve on generated puzzle | Deduces every cell without removing any cell, logging explanations | | |
