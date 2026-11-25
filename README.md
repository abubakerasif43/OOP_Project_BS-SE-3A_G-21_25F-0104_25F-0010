# The Locker Heist

A console detective game in C++ built with Object Oriented Programming principles.
CL1004 - Object Oriented Programming, Fall 2026 (FAST-NUCES Chiniot-Faisalabad).

## Team
| Name | Roll Number | Work |
|------|-------------|------|
| Student 1 | 25F-XXXX | Modules ... |
| Student 2 | 25F-XXXX | Modules ... |

## How to build and run (Visual Studio 2022)
1. Open `LockerHeist.sln` (or create a *Console App* project and add `heist.h`, `heist.cpp`, `main.cpp`).
2. Make sure `clue.txt`, `locations.txt`, `characters.txt`, `rules.txt`, `about.txt`
   and the folder `leader/` (with `scoreBoard.txt`) are in the **project folder**
   (the same folder as `main.cpp`).
3. Press **F5** (Debug > Start Debugging). Visual Studio runs the program from the project folder.
4. If you start the `.exe` by double-clicking, the same text files must be next to the `.exe`.

## How to play
1. Main menu -> `[1] New Game`, enter a detective name (use `_` or `.` instead of a space).
2. Each turn: visit a location, interview a person, view the board (free), form a word or accuse.
3. Every location gives one letter of Word 1 (7 letters); every person gives one letter of Word 2 (8 letters).
4. When a row is full, choose `[4] Form a Word` and type it. Both words together point to the culprit's role.
5. Accuse the right suspect before credibility reaches 0 or the 25 turns are used.

## Rules we implemented (and small decisions where the manual left room)
* Credibility needed to interview: Victim >= 80, Child >= 75, Partners >= 50, PA >= 35, House help: always.
* Wrong turn = -5 credibility (searching/interviewing again, interviewing someone while credibility is too low,
  forming a word before the row is full, accusing an innocent person).
* Wrong word = -10 credibility; the game then asks for the word again (press Enter to cancel).
* Viewing the board is free. Answering `N` to a "search again?" question costs nothing.
* A wrong menu number or bad Y/N answer is reported but costs nothing.
* Accusation is allowed at any time; a correct accusation wins even before the words are solved.
* `Quit` returns to the main menu and does not save a score.
* The STL containers (vector, map ...) are not used. Only `<iostream>`, `<fstream>`, `<string>`, `<cstdlib>`, `<ctime>`.
* Own data set: names, nationalities and the seven word pairs in the .txt files were changed
  (headings kept the same as the manual).

## Modules
Phase 1: 1 (3-file structure, struct, enum), 2 (game initialisation), 3 (character hierarchy), 4 (Cottage, Scrabble), 5 (TileRack, Clue)
Phase 2: 6 (file handling, score board), 7 (exceptions), 8 (DynamicArray template)
Phase 3: 9 (abstract Character), 10 (relationships), 11 (operators, friend), 12 (Singleton GameEngine)
Phase 4: 13 (menus), 14 (completion conditions)

## Known limitations
1. Console only; the screen is cleared with `system("cls")` (Windows).
2. The .txt files must keep the exact column order and seven profiles.
3. Letter positions are fixed in the files; only the culprit is random.
4. One game at a time; a quit game cannot be resumed.
5. The score board is append-only.
