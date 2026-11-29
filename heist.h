// ============================================================================
//  heist.h  -  THE LOCKER HEIST (CL1004 OOP Semester Project)
//  This header DECLARES every enum, struct, exception and class of the game.
//  The code that makes them work lives in heist.cpp, and main.cpp only runs
//  the GameEngine. (Module 1: 3-file structure)
// ============================================================================
#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// ============================================================================
//  MODULE 1 : ENUMERATIONS
//  Enums give readable names to a fixed set of choices instead of "magic
//  numbers". "enum class" keeps the names inside their own scope, so the
//  word Exit can be used in both GameState and MenuChoice without clashing.
// ============================================================================

// Which stage of the program the game is currently in.
enum class GameState { Menu, Playing, Won, Lost, Exit };

// The five options of the Main Menu (numbers match what the player types).
enum class MenuChoice { NewGame = 1, LeaderBoard = 2, About = 3, Rules = 4, Exit = 5 };

// Which of the two Scrabble rows a letter belongs to.
enum class WordRow { Word1 = 1, Word2 = 2 };

// What kind of credibility penalty an error should cost the detective.
enum class PenaltyKind { None, WrongTurn, WrongWord };

// ============================================================================
//  MODULE 1 : STRUCTURES
//  Structs bundle related data together so it can be passed around as one
//  unit (code reusability). They also carry their own friend stream operators.
// ============================================================================

// One square of the Scrabble board / one slot of a rack.
struct Tile
{
    char tileLetter;   // the letter written on the tile (' ' = blank)
    bool filled;       // true once a letter has been put on it

    Tile() : tileLetter(' '), filled(false) {}
    Tile(char letter, bool isFilled) : tileLetter(letter), filled(isFilled) {}

    // Module 11: friend stream operators
    friend ostream& operator<<(ostream& out, const Tile& tile);
    friend istream& operator>>(istream& in, Tile& tile);
};

// Module 11: equality operator - two tiles are equal when their letters match
// (upper/lower case is ignored). Used to verify letters coming from the files.
bool operator==(const Tile& left, const Tile& right);
bool operator!=(const Tile& left, const Tile& right);

// A Clue is the "carrier" that moves one letter from a Location or a Character
// to the Scrabble board.
struct Clue
{
    char clueLetter;     // the letter
    int cluePosition;    // its position on the row (1 based)
    WordRow clueRow;     // Word1 or Word2

    Clue() : clueLetter(' '), cluePosition(0), clueRow(WordRow::Word1) {}
    Clue(char letter, int position, WordRow row)
        : clueLetter(letter), cluePosition(position), clueRow(row) {}
};

// One searchable place inside the cottage (gives a letter for Word 1).
struct Location
{
    string locName;        // e.g. Study_Room
    char letterClueLoc;    // letter hidden here
    int boardPosLoc;       // where that letter goes on Word 1
    WordRow locRow;        // always Word1 for locations
    bool locSearchFlag;    // has the detective searched it already?

    Location()
        : locName(""), letterClueLoc(' '), boardPosLoc(0),
          locRow(WordRow::Word1), locSearchFlag(false) {}

    friend ostream& operator<<(ostream& out, const Location& location);
    friend istream& operator>>(istream& in, Location& location);
};

// ============================================================================
//  MODULE 7 : EXCEPTION CLASSES
//  Every problem that can happen in the game has its own exception class.
//  They are thrown by Scrabble, TileRack, Cottage, GameEngine ... and all of
//  them are caught in main().
// ============================================================================
class GameException
{
protected:
    string message;          // text shown to the player
    PenaltyKind penalty;     // how much this mistake costs the detective

public:
    GameException(const string& text, PenaltyKind kind = PenaltyKind::None)
        : message(text), penalty(kind) {}
    virtual ~GameException() {}

    virtual string getTitle() const { return "Game Error"; }
    virtual bool shouldStopGame() const { return false; }
    string getMessage() const { return message; }
    PenaltyKind getPenaltyKind() const { return penalty; }
};

// Bad keyboard input (letters instead of numbers, wrong Y/N, bad name ...)
class InvalidInputException : public GameException
{
public:
    InvalidInputException(const string& text) : GameException(text) {}
    string getTitle() const { return "Invalid Input"; }
};

// The typed word is not the correct word  (-10 credibility)
class InvalidWordException : public GameException
{
public:
    InvalidWordException(const string& text)
        : GameException(text, PenaltyKind::WrongWord) {}
    string getTitle() const { return "Wrong Word"; }
};

// Position outside the board / array, or letter that does not belong there
class InvalidPositionException : public GameException
{
public:
    InvalidPositionException(const string& text) : GameException(text) {}
    string getTitle() const { return "Invalid Position"; }
};

// Trying to put a tile on a slot that already holds a letter
class SlotFilledException : public GameException
{
public:
    SlotFilledException(const string& text) : GameException(text) {}
    string getTitle() const { return "Slot Already Filled"; }
};

// Adding a tile to a rack that has no free slot
class RackFullException : public GameException
{
public:
    RackFullException(const string& text) : GameException(text) {}
    string getTitle() const { return "Rack Full"; }
};

// Removing a tile from a rack that does not have it / is empty
class RackEmptyException : public GameException
{
public:
    RackEmptyException(const string& text) : GameException(text) {}
    string getTitle() const { return "Rack Empty"; }
};

// Trying to form a word before the whole row is filled  (-5 credibility)
class RowIncompleteException : public GameException
{
public:
    RowIncompleteException(const string& text)
        : GameException(text, PenaltyKind::WrongTurn) {}
    string getTitle() const { return "Word Not Complete"; }
};

// Interviewing someone while credibility is below their limit  (-5)
class CredibilityTooLowException : public GameException
{
public:
    CredibilityTooLowException(const string& text)
        : GameException(text, PenaltyKind::WrongTurn) {}
    string getTitle() const { return "Credibility Too Low"; }
};

// Visiting / interviewing the same thing again - a wasted turn  (-5)
class RepeatedActionException : public GameException
{
public:
    RepeatedActionException(const string& text)
        : GameException(text, PenaltyKind::WrongTurn) {}
    string getTitle() const { return "Wasted Turn"; }
};

// Accusing an innocent person  (-5)
class WrongAccusationException : public GameException
{
public:
    WrongAccusationException(const string& text)
        : GameException(text, PenaltyKind::WrongTurn) {}
    string getTitle() const { return "Wrong Accusation"; }
};

// A .txt file is missing, cannot be written, or has a broken format
class FileException : public GameException
{
public:
    FileException(const string& text) : GameException(text) {}
    string getTitle() const { return "File Error"; }
};

// Keyboard input was closed (Ctrl+Z / Ctrl+D) - the game must stop
class InputEndedException : public GameException
{
public:
    InputEndedException() : GameException("Input stream closed.") {}
    string getTitle() const { return "Input Closed"; }
    bool shouldStopGame() const { return true; }
};

// ============================================================================
//  MODULE 8 : TEMPLATE  DynamicArray<T>
//  A small generic array that owns its memory. Cottage, Scrabble and TileRack
//  use it instead of raw new[] / delete[] (the old raw version is kept in
//  comments inside those classes).
// ============================================================================
template <typename T>
class DynamicArray
{
private:
    T* items;       // the heap memory
    int length;     // how many slots exist

public:
    // Allocate "size" default-constructed slots
    explicit DynamicArray(int size = 0) : items(nullptr), length(size)
    {
        if (size < 0)
            throw InvalidPositionException("Array size cannot be negative.");

        if (length > 0)
            items = new T[length];
    }
    // Deep copy: allocate a NEW block and copy every element
    DynamicArray(const DynamicArray& other) : items(nullptr), length(other.length)
    {
        if (length > 0)
        {
            items = new T[length];
            for (int i = 0; i < length; i++)
                items[i] = other.items[i];
        }
    }

    // Deep-copy assignment: free our old block first, then copy
    DynamicArray& operator=(const DynamicArray& other)
    {
        if (this != &other)              // protect against  a = a
        {
            delete[] items;
            items = nullptr;
            length = other.length;
            if (length > 0)
            {
                items = new T[length];
                for (int i = 0; i < length; i++)
                    items[i] = other.items[i];
            }
        }
        return *this;
    }

    ~DynamicArray() { delete[] items; }

    int size() const { return length; }

    // Checked access - a bad index throws instead of crashing
    T& operator[](int index)
    {
        if (index < 0 || index >= length)
            throw InvalidPositionException("Index " + to_string(index + 1) + " is outside the array.");
        return items[index];
    }

    const T& operator[](int index) const
    {
        if (index < 0 || index >= length)
            throw InvalidPositionException("Index " + to_string(index + 1) + " is outside the array.");
        return items[index];
    }
};

// ============================================================================
//  SMALL HELPER FUNCTIONS (text handling, used by files and input code)
// ============================================================================
string trimText(const string& text);                  // remove spaces / \r / \n at both ends
string toUpperText(const string& text);               // "abc" -> "ABC"
char toUpperChar(char letter);                        // 'a'  -> 'A'
string prettyName(const string& text);                // "Study_Room" -> "Study Room"
bool tryParseInt(const string& text, int& result);    // safe text -> int (accepts a leading '-')
int splitLine(const string& line, char delimiter, string parts[], int maxParts);
int readDataLines(const string& fileName, string lines[], int maxLines);

// ============================================================================
//  MODULE 3 / 9 : CHARACTER HIERARCHY
//
//   Character (abstract)
//     |-- Victim
//     |-- Detective
//     '-- Suspect (abstract)
//           |-- BusinessRelations (virtual base Suspect)
//           |       |-- Partner  (Partner 1, Partner 2)
//           |       '-- PA   <---- also inherits CloseRelations (DIAMOND)
//           |-- HouseHelp
//           |       |-- Cook / Guard / Servant
//           '-- CloseRelations (virtual base Suspect)
//                   |-- OwnersChild
//                   '-- PA
// ============================================================================

// Abstract base class: you can never create a plain Character, only one of the
// derived roles. display() is PURE virtual so every role must write its own.
class Character
{
    // Module 11: the engine is allowed to touch Character's protected data
    friend class GameEngine;

protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    bool interviewed;     // has the detective already talked to this person?

public:
    Character(const string& name, const string& role, const string& nation);
    Character(const Character& other);                 // copy constructor
    Character& operator=(const Character& other);      // copy assignment
    virtual ~Character();                              // virtual => safe delete through base pointer

    // getters / setters (encapsulation)
    string getName() const { return characterName; }
    string getRole() const { return characterRole; }
    string getNationality() const { return nationality; }
    bool isCulpritPerson() const { return isCulprit; }
    void setCulprit(bool value) { isCulprit = value; }
    bool isInterviewed() const { return interviewed; }
    void setInterviewed(bool value) { interviewed = value; }

    // Module 9: polymorphic functions - each role answers in its own way
    virtual void display() const = 0;                  // pure virtual
    virtual Clue getClue() const;                      // letter this person gives (Word 2)
    virtual int getRequiredCredibility() const;        // credibility needed to interview
    virtual bool canBeAccused() const;                 // can the detective accuse them?

    // Module 11: friend stream operators
    friend ostream& operator<<(ostream& out, const Character& character);
    friend istream& operator>>(istream& in, Character& character);
};

// The French business owner. Interviewed like a suspect but never a culprit.
class Victim : public Character
{
private:
    char letterClueChar;     // letter for Word 2
    int boardPosChar;        // its position on Word 2
    WordRow clueRowChar;     // always Word2

public:
    Victim(const string& name, const string& nation, char letter, int position);
    void display() const override;
    Clue getClue() const override;
    int getRequiredCredibility() const override { return 80; }
};

// Forward declaration: Detective owns TileRacks (defined below)
class TileRack;

// Abstract suspect. Holds the Word 2 letter data shared by every suspect.
class Suspect : public Character
{
protected:
    char letterClueChar;
    int boardPosChar;
    WordRow clueRowChar;

public:
    Suspect(const string& name, const string& role, const string& nation,
            char letter, int position);
    Clue getClue() const override;
    bool canBeAccused() const override { return true; }
};

// "virtual public Suspect" is how the DIAMOND PROBLEM is solved: PA reaches
// Suspect through two parents but only ONE Suspect object is created.
class BusinessRelations : virtual public Suspect
{
public:
    BusinessRelations(const string& name, const string& role, const string& nation,
                      char letter, int position);
    int getRequiredCredibility() const override { return 50; }
};

class HouseHelp : public Suspect
{
public:
    HouseHelp(const string& name, const string& role, const string& nation,
              char letter, int position);
    int getRequiredCredibility() const override { return 0; }   // anytime
};

class CloseRelations : virtual public Suspect
{
public:
    CloseRelations(const string& name, const string& role, const string& nation,
                   char letter, int position);
    int getRequiredCredibility() const override { return 75; }
};

class Partner : public BusinessRelations
{
public:
    Partner(const string& name, const string& role, const string& nation,
            char letter, int position);
    void display() const override;
};

// DIAMOND: PA is a BusinessRelation AND a CloseRelation (the owner's bestie)
class PA : public BusinessRelations, public CloseRelations
{
public:
    PA(const string& name, const string& nation, char letter, int position);
    void display() const override;
    // Both parents define this, so PA must say which rule wins
    int getRequiredCredibility() const override { return 35; }
};

class Cook : public HouseHelp
{
public:
    Cook(const string& name, const string& nation, char letter, int position);
    void display() const override;
};

class Guard : public HouseHelp
{
public:
    Guard(const string& name, const string& nation, char letter, int position);
    void display() const override;
};

class Servant : public HouseHelp
{
public:
    Servant(const string& name, const string& nation, char letter, int position);
    void display() const override;
};

class OwnersChild : public CloseRelations
{
private:
    int age;     // 15 - 19, panicked teenager

public:
    OwnersChild(const string& name, const string& nation, char letter, int position);
    void display() const override;
};

// ============================================================================
//  MODULE 5 : TileRack  - the detective's rack of collected letters
// ============================================================================
class TileRack
{
private:
    DynamicArray<Tile> slots;     // Module 8 version (template)
    int tileCount;                // how many slots are in use

    // ---- OLD Module 5 version (raw DMA), kept as a comment as required ----
    // Tile* slots;                       // raw array on the heap
    // int capacity;
    // TileRack(int cap) { capacity = cap; slots = new Tile[capacity]; tileCount = 0; }
    // ~TileRack() { delete[] slots; }

public:
    explicit TileRack(int capacity = 8);
    TileRack(const TileRack& other);                  // deep copy
    TileRack& operator=(const TileRack& other);       // deep copy
    ~TileRack();

    void addTile(char letter);       // throws RackFullException
    void removeTile(char letter);    // throws RackEmptyException
    void clearRack();
    int getCount() const { return tileCount; }
    int getCapacity() const { return slots.size(); }
    bool isFull() const { return tileCount == slots.size(); }
    bool isEmpty() const { return tileCount == 0; }
    void display() const;

    // Module 11: merge two racks with a blank tile between them
    TileRack operator+(const TileRack& other) const;

    friend ostream& operator<<(ostream& out, const TileRack& rack);
};

// ============================================================================
//  DETECTIVE (the player)
// ============================================================================
class Detective : public Character
{
private:
    int credibility;
    int turns;                   // GameEngine increments it, Detective only stores it
    TileRack rackWord1;          // letters collected for Word 1 (7)
    TileRack rackWord2;          // letters collected for Word 2 (8)
    bool word1Solved;
    bool word2Solved;

public:
    Detective(const string& name = "Detective", int startCredibility = 100);
    Detective(const Detective& other);
    Detective& operator=(const Detective& other);
    ~Detective();

    void resetForNewGame(const string& name, int startCredibility);
    void display() const override;

    int getCredibility() const { return credibility; }
    int getTurns() const { return turns; }
    void loseCredibility(int amount);
    void useTurn() { turns++; }

    void storeClue(const Clue& clue);                    // put the letter in the right rack
    void removeFromRack(WordRow row, char letter);
    const TileRack& getRackWord1() const { return rackWord1; }
    const TileRack& getRackWord2() const { return rackWord2; }

    void markWordSolved(WordRow row);
    bool isWordSolved(WordRow row) const;
    bool areBothWordsSolved() const { return word1Solved && word2Solved; }

    bool canInterview(const Character& person) const;
};

// ============================================================================
//  MODULE 4 : Cottage - the seven locations
// ============================================================================
class Cottage
{
private:
    static const int LOCATION_COUNT = 7;
    DynamicArray<Location> locations;   // Module 8 version (template)

    // ---- OLD Module 4 version (raw DMA), kept as a comment as required ----
    // Location** locationList;           // array of pointers
    // Cottage()  { locationList = new Location*[7];
    //              for (int i = 0; i < 7; i++) locationList[i] = new Location; }
    // ~Cottage() { for (int i = 0; i < 7; i++) delete locationList[i];
    //              delete[] locationList; }

public:
    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    // reads locations.txt and keeps the letters of the chosen culprit profile
    void loadLocations(const string& fileName, int profileIndex);
    int getLocationCount() const { return locations.size(); }
    bool isSearched(int index) const;
    string getLocationName(int index) const;
    Clue searchLocation(int index);              // first visit: marks it searched
    Clue peekClue(int index) const;              // later visits: just show again
    void displayLocationMenu() const;
};

// ============================================================================
//  MODULE 4 : Scrabble - the two-row board
// ============================================================================
class Scrabble
{
private:
    static const int WORD1_LENGTH = 7;
    static const int WORD2_LENGTH = 8;

    DynamicArray<Tile> row1;      // 7 slots for Word 1
    DynamicArray<Tile> row2;      // 8 slots for Word 2  (two rows of different length = jagged)
    string targetWord1;
    string targetWord2;
    string pendingGuess;          // last word typed by the player (filled by operator>>)

    // ---- OLD Module 4 version (jagged raw DMA), kept as a comment ----
    // Tile** board;                       // board = new Tile*[2];
    // board[0] = new Tile[7];             // row 1
    // board[1] = new Tile[8];             // row 2
    // delete[] board[0]; delete[] board[1]; delete[] board;

    DynamicArray<Tile>& getRow(WordRow row);
    const DynamicArray<Tile>& getRow(WordRow row) const;
    const string& getTarget(WordRow row) const;

public:
    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void setTargetWords(const string& word1, const string& word2);
    void placeClue(const Clue& clue);               // place + reveal a letter
    bool isRowComplete(WordRow row) const;
    string revealRow(WordRow row) const;            // the letters currently on the row
    bool checkWord(WordRow row, const string& guess) const;
    void displayRow(WordRow row) const;
    string getPendingGuess() const { return pendingGuess; }

    friend ostream& operator<<(ostream& out, const Scrabble& board);
    friend istream& operator>>(istream& in, Scrabble& board);
};

// ============================================================================
//  MODULE 6 : Leader/Score Board  (leader/scoreBoard.txt)
// ============================================================================
class LeaderScoreBoard
{
private:
    string fileName;

public:
    LeaderScoreBoard(const string& file = "leader/scoreBoard.txt");

    void addScore(const string& detectiveName, bool won, int credibilityLeft,
                  int turnsLeft, const string& culpritRole);
    void displayAll() const;
    static string todayDate();            // DD-MM-YY
};

// ============================================================================
//  MODULE 12 : GameEngine  - SINGLETON
//  Only one engine can exist. The constructor is private and the only way to
//  get it is GameEngine::getInstance().
//
//  Relationships:
//    Composition : GameEngine owns Detective, Cottage, Scrabble, TileRack
//    Association : GameEngine uses a LeaderScoreBoard owned by main()
//    Aggregation : (inside Cottage) Cottage holds the Location array
//    Friend      : GameEngine is a friend class of Character
//    Dependency  : GameEngine depends on GameException
// ============================================================================
class GameEngine
{
private:
    // ---- Singleton plumbing ----
    static GameEngine* instance;
    GameEngine();
    ~GameEngine();
    GameEngine(const GameEngine&) = delete;
    GameEngine& operator=(const GameEngine&) = delete;

    // ---- fixed numbers of the game ----
    static const int TOTAL_LOCATIONS = 7;
    static const int TOTAL_PEOPLE = 8;      // victim + 7 suspects
    static const int TOTAL_PROFILES = 7;    // 7 possible culprits
    static const int WORD1_LENGTH = 7;
    static const int WORD2_LENGTH = 8;
    static const int DEFAULT_MAX_TURNS = 25;
    static const int DEFAULT_START_CREDIBILITY = 100;
    static const int DEFAULT_TURN_PENALTY = 5;
    static const int DEFAULT_WORD_PENALTY = 10;

    // ---- composition: these objects live and die with the engine ----
    GameState state;
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    TileRack combinedRack;          // Word-1 rack + Word-2 rack (operator+)

    // ---- the eight people (polymorphic pointers) ----
    Character** people;
    int peopleCount;

    // ---- association: owned by main(), only used here ----
    LeaderScoreBoard* scoreBoard;

    // ---- rules (from rules.txt) ----
    int maxTurns;
    int startingCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;

    // ---- this game's secret ----
    string culpritRole;
    string word1;
    string word2;

    // ---- re-entering a wrong word ----
    bool retryPending;
    WordRow retryRow;

    // ---- input / screen helpers ----
    string readLine() const;
    int readNumber(const string& prompt, int minValue, int maxValue) const;
    bool askYesNo(const string& prompt) const;
    void waitForEnter() const;
    void clearScreen() const;

    // ---- setup ----
    void loadRules();
    void readClueFile(string roles[], string firstWords[], string secondWords[]) const;
    void loadCharacters(const string& fileName, int profileIndex);
    Character* createCharacter(const string& name, const string& role,
                               const string& nation, char letter, int position) const;
    void clearPeople();
    string askDetectiveName() const;
    void startNewGame();

    // ---- menus ----
    void showMainMenu() const;
    void showGameMenu() const;
    void showStatus() const;
    void showTextFile(const string& fileName, const string& title) const;

    // ---- game actions (each one is a menu option) ----
    void visitLocation();
    void interviewPerson();
    void viewBoard() const;
    void formWord();
    void accuseSuspect();
    void quitGame();

    // ---- helpers for the actions ----
    void collectClue(const Clue& clue);
    void refreshCombinedRack();
    void attemptWord(WordRow row);
    void onWordSolved(WordRow row);
    const Character* findCulprit() const;
    void checkEndConditions();
    void finishGame();

public:
    static GameEngine* getInstance();        // creates the engine the first time
    static void destroyInstance();

    void setScoreBoard(LeaderScoreBoard* board) { scoreBoard = board; }
    bool runOneStep();                       // one screen of the game; false = quit program
    void handleException(const GameException& error);
};

#endif
