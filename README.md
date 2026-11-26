
# The Locker Heist

A console detective game in C++ built with Object-Oriented Programming principles.

**Course:** CL1004 - Object Oriented Programming, Fall 2026  
**University:** FAST-NUCES Chiniot-Faisalabad

## Team

| Name | Roll Number | Contribution |
|---|---|---|
| Abubaker Asif | 25F-0104 | [Add actual contributions] |
| Anfal Jameel | 25F-0010 | [Add actual contributions] |

## How to Build and Run (Visual Studio 2022)

1. Open `LockerHeist.sln` in Visual Studio 2022.
2. Make sure `clue.txt`, `locations.txt`, `characters.txt`, `rules.txt`, `about.txt`, and the `leader/` folder containing `scoreBoard.txt` are in the correct project folder.
3. Press **F5** or select Debug → Start Debugging.
4. If running the `.exe` directly, ensure the required text files are available in its working directory.

## How to Play

1. Open the main menu and select `[1] New Game`.
2. Enter a detective name. Use `_` or `.` instead of spaces.
3. Visit locations, interview characters, view the board, form words, or make an accusation.
4. Each location provides one letter for Word 1 (7 letters), and each character provides one letter for Word 2 (8 letters).
5. When a row is complete, select `[4] Form a Word` and enter the word.
6. Use the two completed words to identify the culprit's role.
7. Accuse the correct suspect before credibility reaches zero or the 25-turn limit is reached.

## Implemented Rules

- Interview credibility requirements:
  - Victim: 80 or above
  - Child: 75 or above
  - Partners: 50 or above
  - PA: 35 or above
  - House help: No minimum requirement
- Wrong turns deduct 5 credibility points.
- Incorrect words deduct 10 credibility points.
- Viewing the board is free.
- Answering `N` to a search-again question costs nothing.
- Invalid menu choices and invalid Y/N responses do not deduct credibility.
- Accusations are allowed at any time.
- A correct accusation wins even if both words have not been solved.
- Selecting Quit returns to the main menu and does not save the score.
- STL containers such as `vector` and `map` are not used.
- The project uses `iostream`, `fstream`, `string`, `cstdlib`, and `ctime`.
- Names, nationalities, and word pairs in the text files have been customized.

## Project Modules

**Phase 1**
- Modules 1–5: Three-file structure, structures, enumerations, game initialization, character hierarchy, Cottage, Scrabble, TileRack, and Clue.

**Phase 2**
- Modules 6–8: File handling, scoreboard, exceptions, and DynamicArray template.

**Phase 3**
- Modules 9–12: Abstract Character, relationships, operator overloading, friend functions, and Singleton GameEngine.

**Phase 4**
- Modules 13–14: Menus and game completion conditions.

## Known Limitations

1. The game is console-based and uses `system("cls")`, which is Windows-specific.
2. Text files must maintain the required column order and seven profiles.
3. Letter positions are fixed in the files; only the culprit is randomized.
4. Only one game can be played at a time; a quit game cannot be resumed.
5. The scoreboard is append-only.

## Testing

Record actual results after performing each test:

1. Starting a new game.
2. Visiting locations and collecting clues.
3. Interviewing different characters.
4. Forming words using collected letters.
5. Making correct and incorrect accusations.
6. Checking the scoreboard.
7. Returning to the main menu.

**Test Results:** [Enter the actual test results here.]

## Additional Project Notes

Any additional features, implementation decisions, or deviations from the project manual should be documented here.
