// ============================================================================
//  heist.cpp  -  THE LOCKER HEIST
//  Implementation (the working code) of everything declared in heist.h
// ============================================================================
#include "heist.h"

// ============================================================================
//  HELPER FUNCTIONS
// ============================================================================

// Cut spaces, tabs and the hidden \r (Windows line ending) from both ends.
string trimText(const string& text)
{
    int start = 0;
    int end = (int)text.size() - 1;
    while (start <= end && (text[start] == ' ' || text[start] == '\t' ||
                            text[start] == '\r' || text[start] == '\n'))
        start++;
    while (end >= start && (text[end] == ' ' || text[end] == '\t' ||
                            text[end] == '\r' || text[end] == '\n'))
        end--;
    return text.substr(start, end - start + 1);
}

char toUpperChar(char letter)
{
    if (letter >= 'a' && letter <= 'z')
        return (char)(letter - 'a' + 'A');
    return letter;
}

string toUpperText(const string& text)
{
    string result = text;
    for (int i = 0; i < (int)result.size(); i++)
        result[i] = toUpperChar(result[i]);
    return result;
}

// Study_Room -> "Study Room"  (only for showing to the player)
string prettyName(const string& text)
{
    string result = text;
    for (int i = 0; i < (int)result.size(); i++)
        if (result[i] == '_')
            result[i] = ' ';
    return result;
}

// Converts text to an int WITHOUT crashing on bad text. Returns false if the
// text is not a whole number. A leading '-' is allowed (rules.txt has -5).
bool tryParseInt(const string& text, int& result)
{
    if (text.empty())
        return false;

    int index = 0;
    bool negative = false;
    if (text[0] == '-')
    {
        negative = true;
        index = 1;
    }
    if (index >= (int)text.size() || (int)text.size() - index > 6)
        return false;                       // nothing after '-', or absurdly long

    int value = 0;
    for (; index < (int)text.size(); index++)
    {
        if (text[index] < '0' || text[index] > '9')
            return false;
        value = value * 10 + (text[index] - '0');
    }
    result = negative ? -value : value;
    return true;
}

// Splits "a|b|c" into parts[0]="a", parts[1]="b", parts[2]="c".
// Returns how many fields the line really had (even if more than maxParts).
int splitLine(const string& line, char delimiter, string parts[], int maxParts)
{
    int fieldCount = 0;
    string current = "";
    for (int i = 0; i <= (int)line.size(); i++)
    {
        if (i == (int)line.size() || line[i] == delimiter)
        {
            if (fieldCount < maxParts)
                parts[fieldCount] = trimText(current);
            fieldCount++;
            current = "";
        }
        else
        {
            current += line[i];
        }
    }
    return fieldCount;
}

// Reads a data file: skips blank lines, skips the first line (the header) and
// stores up to maxLines data lines. Throws FileException if the file is missing.
int readDataLines(const string& fileName, string lines[], int maxLines)
{
    ifstream file(fileName.c_str());
    if (!file)
        throw FileException("File not found: " + fileName);

    string line;
    bool headerSkipped = false;
    int count = 0;
    while (getline(file, line))
    {
        line = trimText(line);
        if (line.empty())
            continue;
        if (!headerSkipped)
        {
            headerSkipped = true;      // first real line is the column header
            continue;
        }
        if (count < maxLines)
        {
            lines[count] = line;
            count++;
        }
    }
    file.close();
    return count;
}

// ============================================================================
//  MODULE 1 : Tile / Location stream operators and Tile comparison
// ============================================================================

ostream& operator<<(ostream& out, const Tile& tile)
{
    if (tile.filled)
        out << "[" << tile.tileLetter << "]";
    else
        out << "[ ]";
    return out;
}

istream& operator>>(istream& in, Tile& tile)
{
    in >> tile.tileLetter;           // read one letter
    tile.tileLetter = toUpperChar(tile.tileLetter);
    tile.filled = true;
    return in;
}

// Two tiles are equal when the letters are the same (ignoring case)
bool operator==(const Tile& left, const Tile& right)
{
    return toUpperChar(left.tileLetter) == toUpperChar(right.tileLetter);
}

bool operator!=(const Tile& left, const Tile& right)
{
    return !(left == right);
}

ostream& operator<<(ostream& out, const Location& location)
{
    out << prettyName(location.locName) << " - "
        << (location.locSearchFlag ? "Searched" : "NOT Searched");
    return out;
}

istream& operator>>(istream& in, Location& location)
{
    in >> location.locName;          // reads the place name
    return in;
}

// ============================================================================
//  MODULE 3 / 9 : CHARACTER CLASSES
// ============================================================================

// ---------------- Character (abstract base) ----------------
Character::Character(const string& name, const string& role, const string& nation)
    : characterName(name), characterRole(role), nationality(nation),
      isCulprit(false), interviewed(false)
{
}

Character::Character(const Character& other)
    : characterName(other.characterName), characterRole(other.characterRole),
      nationality(other.nationality), isCulprit(other.isCulprit),
      interviewed(other.interviewed)
{
}

Character& Character::operator=(const Character& other)
{
    if (this != &other)
    {
        characterName = other.characterName;
        characterRole = other.characterRole;
        nationality = other.nationality;
        isCulprit = other.isCulprit;
        interviewed = other.interviewed;
    }
    return *this;
}

// Virtual destructor: deleting a Cook through a Character* still runs ~Cook()
Character::~Character()
{
}

// Default behaviour: most characters (like the Detective) give no letter
Clue Character::getClue() const
{
    throw InvalidInputException(characterName + " has no clue to give.");
}

int Character::getRequiredCredibility() const
{
    return 0;
}

bool Character::canBeAccused() const
{
    return false;
}

ostream& operator<<(ostream& out, const Character& character)
{
    out << character.characterName << " (" << character.characterRole
        << ", " << character.nationality << ")";
    return out;
}

// Reads a name typed by the user into the character
istream& operator>>(istream& in, Character& character)
{
    string typedName;
    getline(in, typedName);
    character.characterName = trimText(typedName);
    return in;
}

// ---------------- Victim ----------------
Victim::Victim(const string& name, const string& nation, char letter, int position)
    : Character(name, "Victim", nation),
      letterClueChar(letter), boardPosChar(position), clueRowChar(WordRow::Word2)
{
}

void Victim::display() const
{
    cout << "Victim: " << characterName << ", " << nationality
         << " business owner of the cottage." << endl;
}

Clue Victim::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

// ---------------- Suspect ----------------
Suspect::Suspect(const string& name, const string& role, const string& nation,
                 char letter, int position)
    : Character(name, role, nation),
      letterClueChar(letter), boardPosChar(position), clueRowChar(WordRow::Word2)
{
}

Clue Suspect::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

// ---------------- middle classes ----------------
// NOTE: because Suspect is a VIRTUAL base, the class at the very bottom of the
// hierarchy (Partner, PA, OwnersChild) builds the Suspect part itself. The
// Suspect(...) call written here is only used when these classes are built alone.
BusinessRelations::BusinessRelations(const string& name, const string& role,
                                     const string& nation, char letter, int position)
    : Suspect(name, role, nation, letter, position)
{
}

HouseHelp::HouseHelp(const string& name, const string& role, const string& nation,
                     char letter, int position)
    : Suspect(name, role, nation, letter, position)
{
}

CloseRelations::CloseRelations(const string& name, const string& role,
                               const string& nation, char letter, int position)
    : Suspect(name, role, nation, letter, position)
{
}

// ---------------- concrete suspects ----------------
Partner::Partner(const string& name, const string& role, const string& nation,
                 char letter, int position)
    : Suspect(name, role, nation, letter, position),            // virtual base first
      BusinessRelations(name, role, nation, letter, position)
{
}

void Partner::display() const
{
    cout << characterRole << ": " << characterName << ", " << nationality
         << " business partner of the owner." << endl;
}

PA::PA(const string& name, const string& nation, char letter, int position)
    : Suspect(name, "PA", nation, letter, position),            // build the ONE Suspect
      BusinessRelations(name, "PA", nation, letter, position),
      CloseRelations(name, "PA", nation, letter, position)
{
}

void PA::display() const
{
    cout << "PA: " << characterName << ", " << nationality
         << " personal assistant - the owner's right hand and best friend." << endl;
}

Cook::Cook(const string& name, const string& nation, char letter, int position)
    : HouseHelp(name, "Cook", nation, letter, position)
{
}

void Cook::display() const
{
    cout << "Cook: " << characterName << ", " << nationality
         << " cook who runs the kitchen." << endl;
}

Guard::Guard(const string& name, const string& nation, char letter, int position)
    : HouseHelp(name, "Guard", nation, letter, position)
{
}

void Guard::display() const
{
    cout << "Guard: " << characterName << ", " << nationality
         << " security guard of the cottage." << endl;
}

Servant::Servant(const string& name, const string& nation, char letter, int position)
    : HouseHelp(name, "Servant", nation, letter, position)
{
}

void Servant::display() const
{
    cout << "Servant: " << characterName << ", " << nationality
         << " servant who looks after the house." << endl;
}

OwnersChild::OwnersChild(const string& name, const string& nation, char letter, int position)
    : Suspect(name, "Child", nation, letter, position),
      CloseRelations(name, "Child", nation, letter, position),
      age(16)
{
}

void OwnersChild::display() const
{
    cout << "Child: " << characterName << ", " << nationality
         << " teenager (age " << age << "), very panicked." << endl;
}

// ============================================================================
//  MODULE 5 : TILE RACK
// ============================================================================
TileRack::TileRack(int capacity) : slots(capacity), tileCount(0)
{
}

// Copy constructor: DynamicArray copies itself deeply, we copy the counter
TileRack::TileRack(const TileRack& other) : slots(other.slots), tileCount(other.tileCount)
{
}

TileRack& TileRack::operator=(const TileRack& other)
{
    if (this != &other)
    {
        slots = other.slots;            // DynamicArray::operator= makes a deep copy
        tileCount = other.tileCount;
    }
    return *this;
}

TileRack::~TileRack()
{
    // DynamicArray frees its own memory, nothing else to delete
}

// Put one letter in the next free slot
void TileRack::addTile(char letter)
{
    if (isFull())
        throw RackFullException("The rack is full - no space for letter " + string(1, letter) + ".");
    slots[tileCount] = Tile(toUpperChar(letter), true);
    tileCount++;
}

// Take one letter out and close the gap
void TileRack::removeTile(char letter)
{
    if (isEmpty())
        throw RackEmptyException("The rack is empty - nothing to remove.");

    for (int i = 0; i < tileCount; i++)
    {
        if (slots[i] == Tile(letter, true))
        {
            for (int j = i; j < tileCount - 1; j++)     // shift the rest left
                slots[j] = slots[j + 1];
            slots[tileCount - 1] = Tile();
            tileCount--;
            return;
        }
    }
    throw RackEmptyException("Letter " + string(1, letter) + " is not in the rack.");
}

void TileRack::clearRack()
{
    for (int i = 0; i < tileCount; i++)
        slots[i] = Tile();
    tileCount = 0;
}

void TileRack::display() const
{
    if (isEmpty())
    {
        cout << "(empty)";
        return;
    }
    for (int i = 0; i < tileCount; i++)
    {
        if (slots[i].tileLetter == ' ')
        {
            if (i < tileCount - 1)       // show the divider only if letters follow it
                cout << "| ";
        }
        else
            cout << slots[i].tileLetter << " ";
    }
}

// Module 11: rackA + rackB  ->  letters of A, one blank tile, letters of B
TileRack TileRack::operator+(const TileRack& other) const
{
    TileRack merged(getCapacity() + other.getCapacity() + 1);
    for (int i = 0; i < tileCount; i++)
        merged.addTile(slots[i].tileLetter);
    merged.addTile(' ');
    for (int i = 0; i < other.tileCount; i++)
        merged.addTile(other.slots[i].tileLetter);
    return merged;
}

ostream& operator<<(ostream& out, const TileRack& rack)
{
    if (rack.isEmpty())
    {
        out << "(empty)";
        return out;
    }
    for (int i = 0; i < rack.tileCount; i++)
    {
        if (rack.slots[i].tileLetter == ' ')
        {
            if (i < rack.tileCount - 1)  // show the divider only if letters follow it
                out << "| ";
        }
        else
            out << rack.slots[i].tileLetter << " ";
    }
    return out;
}

// ============================================================================
//  DETECTIVE
// ============================================================================
Detective::Detective(const string& name, int startCredibility)
    : Character(name, "Detective", "Pakistani"),
      credibility(startCredibility), turns(0),
      rackWord1(7), rackWord2(8), word1Solved(false), word2Solved(false)
{
}

Detective::Detective(const Detective& other)
    : Character(other),
      credibility(other.credibility), turns(other.turns),
      rackWord1(other.rackWord1), rackWord2(other.rackWord2),
      word1Solved(other.word1Solved), word2Solved(other.word2Solved)
{
}

Detective& Detective::operator=(const Detective& other)
{
    if (this != &other)
    {
        Character::operator=(other);
        credibility = other.credibility;
        turns = other.turns;
        rackWord1 = other.rackWord1;
        rackWord2 = other.rackWord2;
        word1Solved = other.word1Solved;
        word2Solved = other.word2Solved;
    }
    return *this;
}

Detective::~Detective()
{
}

// Start a brand new investigation with a fresh name, credibility and racks
void Detective::resetForNewGame(const string& name, int startCredibility)
{
    characterName = name;
    credibility = startCredibility;
    turns = 0;
    rackWord1.clearRack();
    rackWord2.clearRack();
    word1Solved = false;
    word2Solved = false;
    interviewed = false;
}

void Detective::display() const
{
    cout << "Detective " << characterName << " | Credibility: " << credibility
         << " | Turns used: " << turns << endl;
}

void Detective::loseCredibility(int amount)
{
    credibility -= amount;
    if (credibility < 0)
        credibility = 0;               // never show a negative score
}

// Each collected letter goes into the rack of its own word
void Detective::storeClue(const Clue& clue)
{
    if (clue.clueRow == WordRow::Word1)
        rackWord1.addTile(clue.clueLetter);
    else
        rackWord2.addTile(clue.clueLetter);
}

void Detective::removeFromRack(WordRow row, char letter)
{
    if (row == WordRow::Word1)
        rackWord1.removeTile(letter);
    else
        rackWord2.removeTile(letter);
}

void Detective::markWordSolved(WordRow row)
{
    if (row == WordRow::Word1)
        word1Solved = true;
    else
        word2Solved = true;
}

bool Detective::isWordSolved(WordRow row) const
{
    return (row == WordRow::Word1) ? word1Solved : word2Solved;
}

// Polymorphism at work: each person decides how much credibility they demand
bool Detective::canInterview(const Character& person) const
{
    return credibility >= person.getRequiredCredibility();
}

// ============================================================================
//  MODULE 4 : COTTAGE
// ============================================================================
Cottage::Cottage() : locations(LOCATION_COUNT)
{
}

Cottage::Cottage(const Cottage& other) : locations(other.locations)
{
}

Cottage& Cottage::operator=(const Cottage& other)
{
    if (this != &other)
        locations = other.locations;
    return *this;
}

// The DynamicArray frees the locations by itself.
// (Old raw version:  for each i  delete locationList[i];  delete[] locationList;)
Cottage::~Cottage()
{
}

// Reads locations.txt. Every line looks like
//   Place|W1Pos|Cook|Guard|Servant|P1|P2|PA|Child
// We keep only the letter from the column of the chosen culprit profile.
void Cottage::loadLocations(const string& fileName, int profileIndex)
{
    string lines[LOCATION_COUNT];
    int count = readDataLines(fileName, lines, LOCATION_COUNT);
    if (count != LOCATION_COUNT)
        throw FileException(fileName + " is corrupted: it must have exactly 7 locations.");

    for (int i = 0; i < LOCATION_COUNT; i++)
    {
        string fields[9];
        int fieldCount = splitLine(lines[i], '|', fields, 9);
        if (fieldCount != 9)
            throw FileException(fileName + " is corrupted at line " + to_string(i + 2) + ".");

        int position = 0;
        if (!tryParseInt(fields[1], position) || position < 1 || position > 7)
            throw FileException(fileName + ": bad board position at line " + to_string(i + 2) + ".");

        string letterText = fields[2 + profileIndex];
        if (letterText.size() != 1)
            throw FileException(fileName + ": bad letter at line " + to_string(i + 2) + ".");

        locations[i].locName = fields[0];
        locations[i].boardPosLoc = position;
        locations[i].letterClueLoc = toUpperChar(letterText[0]);
        locations[i].locRow = WordRow::Word1;
        locations[i].locSearchFlag = false;
    }
}

bool Cottage::isSearched(int index) const
{
    return locations[index].locSearchFlag;
}

string Cottage::getLocationName(int index) const
{
    return locations[index].locName;
}

// First visit: remember that it has been searched and hand over the clue
Clue Cottage::searchLocation(int index)
{
    locations[index].locSearchFlag = true;
    return peekClue(index);
}

Clue Cottage::peekClue(int index) const
{
    const Location& place = locations[index];
    return Clue(place.letterClueLoc, place.boardPosLoc, place.locRow);
}

void Cottage::displayLocationMenu() const
{
    cout << "\n====== Location Menu ======\n";
    for (int i = 0; i < locations.size(); i++)
        cout << "[" << (i + 1) << "] " << locations[i] << "\n";
    cout << "===========================\n";
}

// ============================================================================
//  MODULE 4 : SCRABBLE
// ============================================================================
Scrabble::Scrabble()
    : row1(WORD1_LENGTH), row2(WORD2_LENGTH), targetWord1(""), targetWord2(""), pendingGuess("")
{
}

Scrabble::Scrabble(const Scrabble& other)
    : row1(other.row1), row2(other.row2),
      targetWord1(other.targetWord1), targetWord2(other.targetWord2),
      pendingGuess(other.pendingGuess)
{
}

Scrabble& Scrabble::operator=(const Scrabble& other)
{
    if (this != &other)
    {
        row1 = other.row1;
        row2 = other.row2;
        targetWord1 = other.targetWord1;
        targetWord2 = other.targetWord2;
        pendingGuess = other.pendingGuess;
    }
    return *this;
}

Scrabble::~Scrabble()
{
}

DynamicArray<Tile>& Scrabble::getRow(WordRow row)
{
    return (row == WordRow::Word1) ? row1 : row2;
}

const DynamicArray<Tile>& Scrabble::getRow(WordRow row) const
{
    return (row == WordRow::Word1) ? row1 : row2;
}

const string& Scrabble::getTarget(WordRow row) const
{
    return (row == WordRow::Word1) ? targetWord1 : targetWord2;
}

// Stores the two secret words (from clue.txt) and empties the board
void Scrabble::setTargetWords(const string& word1, const string& word2)
{
    if ((int)word1.size() != WORD1_LENGTH || (int)word2.size() != WORD2_LENGTH)
        throw FileException("clue.txt is corrupted: Word_1 needs 7 letters and Word_2 needs 8 letters.");

    targetWord1 = toUpperText(word1);
    targetWord2 = toUpperText(word2);
    row1 = DynamicArray<Tile>(WORD1_LENGTH);      // fresh empty rows
    row2 = DynamicArray<Tile>(WORD2_LENGTH);
    pendingGuess = "";
}

// Place + reveal: put the clue's letter on the board at its position.
void Scrabble::placeClue(const Clue& clue)
{
    DynamicArray<Tile>& row = getRow(clue.clueRow);
    const string& target = getTarget(clue.clueRow);
    int index = clue.cluePosition - 1;

    // 1) is the position real?
    if (index < 0 || index >= row.size() || index >= (int)target.size())
        throw InvalidPositionException("Position " + to_string(clue.cluePosition) +
                                       " does not exist on this row.");
    // 2) is the slot still empty?
    if (row[index].filled)
        throw SlotFilledException("Slot " + to_string(clue.cluePosition) + " is already filled.");
    // 3) does the letter really belong there? (uses the overloaded == for Tile)
    Tile expected(target[index], true);
    Tile incoming(clue.clueLetter, true);
    if (incoming != expected)
        throw InvalidPositionException("Letter " + string(1, clue.clueLetter) +
                                       " does not belong at position " + to_string(clue.cluePosition) + ".");

    row[index] = incoming;
}

bool Scrabble::isRowComplete(WordRow row) const
{
    const DynamicArray<Tile>& slots = getRow(row);
    for (int i = 0; i < slots.size(); i++)
        if (!slots[i].filled)
            return false;
    return true;
}

// Returns the letters sitting on the row (a '_' for empty slots)
string Scrabble::revealRow(WordRow row) const
{
    const DynamicArray<Tile>& slots = getRow(row);
    string word = "";
    for (int i = 0; i < slots.size(); i++)
        word += slots[i].filled ? slots[i].tileLetter : '_';
    return word;
}

// Word completion check. A row must be full before a word can be formed.
bool Scrabble::checkWord(WordRow row, const string& guess) const
{
    if (!isRowComplete(row))
        throw RowIncompleteException("The row is not completely filled yet.");
    return toUpperText(trimText(guess)) == getTarget(row);
}

void Scrabble::displayRow(WordRow row) const
{
    const DynamicArray<Tile>& slots = getRow(row);
    cout << "  Word " << (int)row << ": ";
    for (int i = 0; i < slots.size(); i++)
        cout << slots[i] << " ";
    if (isRowComplete(row))
        cout << " -> COMPLETE";
    cout << "\n";
}

ostream& operator<<(ostream& out, const Scrabble& board)
{
    out << "Scrabble:\n";
    const DynamicArray<Tile>* rows[2] = { &board.row1, &board.row2 };
    for (int r = 0; r < 2; r++)
    {
        out << "  Word " << (r + 1) << ": ";
        for (int i = 0; i < rows[r]->size(); i++)
            out << (*rows[r])[i] << " ";
        WordRow rowId = (r == 0) ? WordRow::Word1 : WordRow::Word2;
        if (board.isRowComplete(rowId))
            out << " -> COMPLETE";
        out << "\n";
    }
    return out;
}

// Reads one typed line (the player's word guess) into the board
istream& operator>>(istream& in, Scrabble& board)
{
    string typed;
    if (getline(in, typed))
        board.pendingGuess = toUpperText(trimText(typed));
    return in;
}

// ============================================================================
//  MODULE 6 : LEADER / SCORE BOARD
// ============================================================================
LeaderScoreBoard::LeaderScoreBoard(const string& file) : fileName(file)
{
}

// Today's date as DD-MM-YY
string LeaderScoreBoard::todayDate()
{
    time_t now = time(0);
    tm timeInfo;
#ifdef _WIN32
    localtime_s(&timeInfo, &now);      // Windows version (safe)
#else
    localtime_r(&now, &timeInfo);      // Linux / Mac version
#endif
    string day = to_string(timeInfo.tm_mday);
    string month = to_string(timeInfo.tm_mon + 1);
    string year = to_string(timeInfo.tm_year % 100);
    if (day.size() < 2)   day = "0" + day;
    if (month.size() < 2) month = "0" + month;
    if (year.size() < 2)  year = "0" + year;
    return day + "-" + month + "-" + year;
}

// Adds one line at the END of the file:  Name|WIN|35|07|Partner_2|10-10-26
void LeaderScoreBoard::addScore(const string& detectiveName, bool won, int credibilityLeft,
                                int turnsLeft, const string& culpritRole)
{
    ofstream file(fileName.c_str(), ios::app);      // ios::app = append, never erase
    if (!file)
        throw FileException("Could not write to " + fileName +
                            " (does the 'leader' folder exist next to the program?)");

    string turnsText = to_string(turnsLeft);
    if (turnsText.size() < 2)
        turnsText = "0" + turnsText;

    string roleText = culpritRole;                  // "Partner 2" -> "Partner_2"
    for (int i = 0; i < (int)roleText.size(); i++)
        if (roleText[i] == ' ')
            roleText[i] = '_';

    file << detectiveName << "|" << (won ? "WIN" : "LOSE") << "|" << credibilityLeft
         << "|" << turnsText << "|" << roleText << "|" << todayDate() << "\n";
    file.close();
}

// Pads text with spaces so table columns line up
static string padRight(const string& text, int width)
{
    string result = text;
    while ((int)result.size() < width)
        result += ' ';
    return result;
}


void LeaderScoreBoard::displayAll() const
{
    ifstream file(fileName.c_str());
    if (!file)
        throw FileException("Score board file not found: " + fileName);

    cout << "\n================ LEADER / SCORE BOARD ================\n";

    string line;
    bool headerSeen = false;
    int rows = 0;

    while (getline(file, line))
    {
        line = trimText(line);

        if (line.empty())
            continue;

        string fields[6];
        int count = splitLine(line, '|', fields, 6);

        if (count != 6)
            throw FileException(fileName + " is corrupted: a line does not have 6 columns.");

        if (!headerSeen)
        {
            if (fields[0] != "Detective" ||
                fields[1] != "Result" ||
                fields[2] != "Credibility" ||
                fields[3] != "Turns_Left" ||
                fields[4] != "Culprit" ||
                fields[5] != "Date")
            {
                throw FileException(fileName + " is corrupted: invalid scoreboard header.");
            }

            cout << padRight(fields[0], 14) << padRight(fields[1], 8)
                << padRight(fields[2], 12) << padRight(fields[3], 11)
                << padRight(fields[4], 12) << fields[5] << "\n";

            cout << "------------------------------------------------------\n";
            headerSeen = true;
            continue;
        }
        
        cout << padRight(fields[0], 14) << padRight(fields[1], 8)
            << padRight(fields[2], 12) << padRight(fields[3], 11)
            << padRight(fields[4], 12) << fields[5] << "\n";

        rows++;
    }

    if (rows == 0)
        cout << "(no games played yet)\n";

    cout << "======================================================\n";
}

// ============================================================================
//  MODULE 12 : GAME ENGINE (Singleton)
// ============================================================================
GameEngine* GameEngine::instance = nullptr;      // no engine exists yet

GameEngine* GameEngine::getInstance()
{
    if (instance == nullptr)
        instance = new GameEngine();             // created only the first time
    return instance;
}

void GameEngine::destroyInstance()
{
    delete instance;
    instance = nullptr;
}

GameEngine::GameEngine()
    : state(GameState::Menu), detective("Detective", DEFAULT_START_CREDIBILITY),
      cottage(), scrabble(), combinedRack(WORD1_LENGTH + WORD2_LENGTH + 1),
      people(nullptr), peopleCount(0), scoreBoard(nullptr),
      maxTurns(DEFAULT_MAX_TURNS), startingCredibility(DEFAULT_START_CREDIBILITY),
      wrongTurnPenalty(DEFAULT_TURN_PENALTY), wrongWordPenalty(DEFAULT_WORD_PENALTY),
      culpritRole(""), word1(""), word2(""), retryPending(false), retryRow(WordRow::Word1)
{
    srand((unsigned)time(0));        // makes the random culprit different every run
}

GameEngine::~GameEngine()
{
    clearPeople();
}

// Free all eight people. delete on a Character* runs the right destructor
// because ~Character() is virtual.
void GameEngine::clearPeople()
{
    if (people != nullptr)
    {
        for (int i = 0; i < peopleCount; i++)
            delete people[i];
        delete[] people;
        people = nullptr;
    }
    peopleCount = 0;
}

// ---------------------- input / screen helpers ----------------------
string GameEngine::readLine() const
{
    string line;
    if (!getline(cin, line))
        throw InputEndedException();
    return trimText(line);
}

// Asks for a number between minValue and maxValue; anything else throws.
int GameEngine::readNumber(const string& prompt, int minValue, int maxValue) const
{
    cout << prompt;
    string line = readLine();
    int value = 0;
    if (!tryParseInt(line, value) || value < minValue || value > maxValue)
        throw InvalidInputException("Please type a number from " + to_string(minValue) +
                                    " to " + to_string(maxValue) + ".");
    return value;
}

bool GameEngine::askYesNo(const string& prompt) const
{
    cout << prompt;
    string line = readLine();
    if (line == "Y" || line == "y")
        return true;
    if (line == "N" || line == "n")
        return false;
    throw InvalidInputException("Please answer with Y or N.");
}

void GameEngine::waitForEnter() const
{
    cout << "\nPress Enter to continue...";
    readLine();
}

void GameEngine::clearScreen() const
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ---------------------- loading the text files ----------------------

// Reads rules.txt. If it is missing or broken we warn the player and use the
// default rules instead (Module 2).
void GameEngine::loadRules()
{
    maxTurns = DEFAULT_MAX_TURNS;
    startingCredibility = DEFAULT_START_CREDIBILITY;
    wrongTurnPenalty = DEFAULT_TURN_PENALTY;
    wrongWordPenalty = DEFAULT_WORD_PENALTY;

    try
    {
        ifstream file("rules.txt");
        if (!file)
            throw FileException("rules.txt was not found.");

        int numbersFound = 0;
        string line;
        while (getline(file, line))
        {
            line = trimText(line);
            if (line.empty())
                continue;

            string parts[2];
            if (splitLine(line, '=', parts, 2) != 2)
                throw FileException("rules.txt is corrupted (a line has no '=').");

            int value = 0;
            if (parts[0] == "Max_Turns" || parts[0] == "Starting_Credibility" ||
                parts[0] == "Every_Wrong_Turn" || parts[0] == "Every_Wrong_Word")
            {
                if (!tryParseInt(parts[1], value))
                    throw FileException("rules.txt is corrupted (" + parts[0] + " is not a number).");
                if (value < 0)
                    value = -value;               // penalties are written as -5, -10
                if (parts[0] == "Max_Turns")             maxTurns = value;
                if (parts[0] == "Starting_Credibility")  startingCredibility = value;
                if (parts[0] == "Every_Wrong_Turn")      wrongTurnPenalty = value;
                if (parts[0] == "Every_Wrong_Word")      wrongWordPenalty = value;
                numbersFound++;
            }
        }
        if (numbersFound < 4 || maxTurns < 1 || startingCredibility < 1)
            throw FileException("rules.txt is corrupted (some rules are missing).");
    }
    catch (const FileException& problem)
    {
        // Local recovery on purpose: the game must still start with default rules
        cout << "[Warning] " << problem.getMessage() << " Using the default rules.\n";
        maxTurns = DEFAULT_MAX_TURNS;
        startingCredibility = DEFAULT_START_CREDIBILITY;
        wrongTurnPenalty = DEFAULT_TURN_PENALTY;
        wrongWordPenalty = DEFAULT_WORD_PENALTY;
    }
}

// Reads the 7 profiles of clue.txt:  Culprit_Role|Word_1|Word_2
void GameEngine::readClueFile(string roles[], string firstWords[], string secondWords[]) const
{
    string lines[TOTAL_PROFILES];
    int count = readDataLines("clue.txt", lines, TOTAL_PROFILES);
    if (count != TOTAL_PROFILES)
        throw FileException("clue.txt is corrupted: it must have exactly 7 profiles.");

    for (int i = 0; i < TOTAL_PROFILES; i++)
    {
        string fields[3];
        if (splitLine(lines[i], '|', fields, 3) != 3)
            throw FileException("clue.txt is corrupted at line " + to_string(i + 2) + ".");
        if ((int)fields[1].size() != WORD1_LENGTH || (int)fields[2].size() != WORD2_LENGTH)
            throw FileException("clue.txt: Word_1 must have 7 letters and Word_2 must have 8 letters (line " +
                                to_string(i + 2) + ").");
        roles[i] = fields[0];
        firstWords[i] = toUpperText(fields[1]);
        secondWords[i] = toUpperText(fields[2]);
    }
}

// Builds the right object (Cook, Guard ...) from the role written in the file.
Character* GameEngine::createCharacter(const string& name, const string& role,
                                       const string& nation, char letter, int position) const
{
    string cleanRole = prettyName(role);          // "Partner_1" and "Partner 1" both work
    if (cleanRole == "Victim")    return new Victim(name, nation, letter, position);
    if (cleanRole == "Cook")      return new Cook(name, nation, letter, position);
    if (cleanRole == "Guard")     return new Guard(name, nation, letter, position);
    if (cleanRole == "Servant")   return new Servant(name, nation, letter, position);
    if (cleanRole == "Child")     return new OwnersChild(name, nation, letter, position);
    if (cleanRole == "PA")        return new PA(name, nation, letter, position);
    if (cleanRole == "Partner 1" || cleanRole == "Partner 2")
        return new Partner(name, cleanRole, nation, letter, position);
    throw FileException("characters.txt has an unknown role: " + role);
}

// Reads characters.txt (8 lines) and creates the people. Only the column of
// the chosen culprit profile is used for the letters. The person whose role
// matches the culprit role gets isCulprit = true.
void GameEngine::loadCharacters(const string& fileName, int profileIndex)
{
    string lines[TOTAL_PEOPLE];
    int count = readDataLines(fileName, lines, TOTAL_PEOPLE);
    if (count != TOTAL_PEOPLE)
        throw FileException(fileName + " is corrupted: it must have exactly 8 characters.");

    // Build into a temporary array first so a bad file never leaves us half-loaded
    Character** fresh = new Character*[TOTAL_PEOPLE];
    for (int i = 0; i < TOTAL_PEOPLE; i++)
        fresh[i] = nullptr;

    try
    {
        for (int i = 0; i < TOTAL_PEOPLE; i++)
        {
            string fields[12];
            if (splitLine(lines[i], '|', fields, 12) != 12)
                throw FileException(fileName + " is corrupted at line " + to_string(i + 2) + ".");

            int position = 0;
            if (!tryParseInt(fields[3], position) || position < 1 || position > WORD2_LENGTH)
                throw FileException(fileName + ": bad board position at line " + to_string(i + 2) + ".");

            string letterText = fields[4 + profileIndex];
            if (letterText.size() != 1)
                throw FileException(fileName + ": bad letter at line " + to_string(i + 2) + ".");

            fresh[i] = createCharacter(fields[0], fields[1], fields[2],
                                       toUpperChar(letterText[0]), position);
            // the isCulprit column of the file is always 0; we decide it here at runtime
            if (prettyName(fields[1]) == prettyName(culpritRole))
                fresh[i]->setCulprit(true);
        }
    }
    catch (...)
    {
        // something failed: free what we made, then pass the error on to main()
        for (int i = 0; i < TOTAL_PEOPLE; i++)
            delete fresh[i];
        delete[] fresh;
        throw;
    }

    clearPeople();                 // remove the previous game's people
    people = fresh;
    peopleCount = TOTAL_PEOPLE;
}

// Asks for the detective name. No spaces allowed - use _ or . instead.
// This loop catches its own error so the player can simply type again.
string GameEngine::askDetectiveName() const
{
    while (true)
    {
        try
        {
            cout << "Enter detective name (use _ or . instead of a space): ";
            string name = readLine();
            if (name.empty())
                throw InvalidInputException("The name cannot be empty.");
            if (name.find(' ') != string::npos)
                throw InvalidInputException("The name cannot contain spaces. Use _ or . instead.");
            if (name.find('|') != string::npos)
                throw InvalidInputException("The name cannot contain the | symbol.");
            return name;
        }
        catch (const InvalidInputException& problem)
        {
            cout << "[" << problem.getTitle() << "] " << problem.getMessage() << "\n";
        }
    }
}

// ---------------------- starting a game ----------------------
void GameEngine::startNewGame()
{
    cout << "\n==============================================\n";
    cout << "          THE LOCKER HEIST - NEW GAME\n";
    cout << "==============================================\n";

    // 1) read the rules and the clue profiles
    loadRules();
    string roles[TOTAL_PROFILES], firstWords[TOTAL_PROFILES], secondWords[TOTAL_PROFILES];
    readClueFile(roles, firstWords, secondWords);

    // 2) secretly pick the culprit (one of 7 profiles)
    int profile = rand() % TOTAL_PROFILES;
    culpritRole = roles[profile];
    word1 = firstWords[profile];
    word2 = secondWords[profile];

    // 3) load the letters of that profile from locations.txt and characters.txt
    cottage.loadLocations("locations.txt", profile);
    loadCharacters("characters.txt", profile);

    // 4) ask the name only after the files are known to be fine
    string name = askDetectiveName();

    // 5) fresh detective, board and racks
    scrabble.setTargetWords(word1, word2);
    detective.resetForNewGame(name, startingCredibility);
    refreshCombinedRack();
    retryPending = false;

    cout << "A culprit has been secretly chosen. The game begins!\n";
    state = GameState::Playing;
}

// ---------------------- menus ----------------------
void GameEngine::showMainMenu() const
{
    cout << "\n=========================================\n";
    cout << "     THE LOCKER HEIST - MAIN MENU\n";
    cout << "=========================================\n";
    cout << "  [1] New Game\n";
    cout << "  [2] View Leader/Score Board\n";
    cout << "  [3] About\n";
    cout << "  [4] Rules\n";
    cout << "  [5] Exit\n";
    cout << "=========================================\n";
}

void GameEngine::showGameMenu() const
{
    cout << "\n==== Game Menu ====\n";
    cout << "[1] Visit a Location\n";
    cout << "[2] Interview a Person\n";
    cout << "[3] View Scrabble Board  (free - no turn)\n";
    cout << "[4] Form a Word\n";
    cout << "[5] Accuse a Suspect\n";
    cout << "[6] Quit\n";
}

void GameEngine::showStatus() const
{
    cout << "\nCredibility: " << detective.getCredibility()
         << " | Turns used: " << detective.getTurns() << " / " << maxTurns << "\n";
    cout << "Rack: ";
    if (detective.getRackWord1().isEmpty() && detective.getRackWord2().isEmpty())
        cout << "(empty)";
    else
        cout << combinedRack;              // operator<< for TileRack
    cout << "\n" << scrabble;              // operator<< for Scrabble
}

// Prints a whole text file (used for About and Rules)
void GameEngine::showTextFile(const string& fileName, const string& title) const
{
    ifstream file(fileName.c_str());
    if (!file)
        throw FileException(title + " file not found: " + fileName);
    cout << "\n";
    string line;
    while (getline(file, line))
        cout << trimText(line) << "\n";
    file.close();
}

// ---------------------- the game actions ----------------------

// Letter goes into the correct rack AND onto the Scrabble board
void GameEngine::collectClue(const Clue& clue)
{
    detective.storeClue(clue);
    scrabble.placeClue(clue);
    refreshCombinedRack();
    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition
         << " of Word " << (int)clue.clueRow << ".\nLetter has been placed.\n";
}

// combinedRack = Word-1 rack + Word-2 rack  (uses operator+ and operator=)
void GameEngine::refreshCombinedRack()
{
    combinedRack = detective.getRackWord1() + detective.getRackWord2();
}

void GameEngine::visitLocation()
{
    cottage.displayLocationMenu();
    int index = readNumber("Pick: ", 1, cottage.getLocationCount()) - 1;
    string placeName = prettyName(cottage.getLocationName(index));

    if (!cottage.isSearched(index))
    {
        cout << "\nYou have NOT searched the " << placeName << " yet.\n";
        if (!askYesNo("Search? (Y/N): "))
        {
            cout << "Going back to the game menu.\n";
            return;                              // no turn used
        }
        detective.useTurn();
        collectClue(cottage.searchLocation(index));
    }
    else
    {
        cout << "\nYou have ALREADY searched the " << placeName << ".\n";
        if (!askYesNo("Search again? (Y/N): "))
        {
            cout << "Going back to the location menu.\n";
            return;                              // no turn used
        }
        detective.useTurn();                     // searching again costs a turn
        Clue again = cottage.peekClue(index);
        cout << "Letter " << again.clueLetter << " is at position " << again.cluePosition
             << " of Word " << (int)again.clueRow << ".\n";
        throw RepeatedActionException("That search gave you nothing new - wasted turn.");
    }
}

void GameEngine::interviewPerson()
{
    cout << "\n====== Character Menu ======\n";
    for (int i = 0; i < peopleCount; i++)
        cout << "[" << (i + 1) << "] " << people[i]->getName() << " (" << people[i]->getRole()
             << ") - " << (people[i]->isInterviewed() ? "Interviewed" : "NOT Interviewed") << "\n";
    cout << "============================\n";

    int index = readNumber("Pick: ", 1, peopleCount) - 1;
    Character* person = people[index];

    if (!person->isInterviewed())
    {
        // Polymorphism: each person has their own credibility limit
        if (!detective.canInterview(*person))
        {
            detective.useTurn();
            throw CredibilityTooLowException(person->getName() + " refuses to talk. You need credibility " +
                                             to_string(person->getRequiredCredibility()) +
                                             " or more (you have " + to_string(detective.getCredibility()) + ").");
        }
        cout << "\nYou have NOT interviewed " << person->getName() << " yet.\n";
        if (!askYesNo("Interview? (Y/N): "))
        {
            cout << "Going back to the game menu.\n";
            return;
        }
        detective.useTurn();
        person->display();                       // polymorphic call
        collectClue(person->getClue());
        person->setInterviewed(true);
    }
    else
    {
        cout << "\nYou have ALREADY interviewed " << person->getName() << ".\n";
        if (!askYesNo("Interview again? (Y/N): "))
        {
            cout << "Going back to the game menu.\n";
            return;
        }
        detective.useTurn();
        Clue again = person->getClue();
        cout << "Letter " << again.clueLetter << " is at position " << again.cluePosition
             << " of Word " << (int)again.clueRow << ".\n";
        throw RepeatedActionException("That interview gave you nothing new - wasted turn.");
    }
}

// Viewing the board is free: no turn, no penalty
void GameEngine::viewBoard() const
{
    cout << "\n" << scrabble;
    cout << "Rack: ";
    if (detective.getRackWord1().isEmpty() && detective.getRackWord2().isEmpty())
        cout << "(empty)";
    else
        cout << combinedRack;
    cout << "\n";
}

void GameEngine::formWord()
{
    int choice = readNumber("Which word? [1] Word 1  [2] Word 2 : ", 1, 2);
    attemptWord(static_cast<WordRow>(choice));
}

// Tries to solve one row. A wrong word throws InvalidWordException (-10) and
// asks for the word again on the next step.
void GameEngine::attemptWord(WordRow row)
{
    if (detective.isWordSolved(row))
    {
        cout << "Word " << (int)row << " is already solved.\n";
        return;
    }

    if (!scrabble.isRowComplete(row))
    {
        detective.useTurn();
        throw RowIncompleteException("Word " + to_string((int)row) +
                                     " is not complete yet: " + scrabble.revealRow(row));
    }

    cout << "Type Word " << (int)row << " (just press Enter to go back): ";
    cin >> scrabble;                             // operator>> reads the guess
    if (!cin)
        throw InputEndedException();
    string guess = scrabble.getPendingGuess();
    if (guess.empty())
    {
        cout << "Cancelled.\n";
        return;
    }

    detective.useTurn();
    if (scrabble.checkWord(row, guess))
    {
        onWordSolved(row);
    }
    else
    {
        retryPending = true;                     // ask again on the next step
        retryRow = row;
        throw InvalidWordException("\"" + guess + "\" is not the correct word.");
    }
}

// A word was typed correctly: remember it, free its letters from the rack and,
// if both words are done, reveal who the culprit is.
void GameEngine::onWordSolved(WordRow row)
{
    detective.markWordSolved(row);
    const string& solved = (row == WordRow::Word1) ? word1 : word2;
    for (int i = 0; i < (int)solved.size(); i++)
        detective.removeFromRack(row, solved[i]);
    refreshCombinedRack();
    cout << "Correct! Word " << (int)row << " = " << solved << "\n";

    if (detective.areBothWordsSolved())
    {
        const Character* culprit = findCulprit();
        cout << "\nBoth words solved:\n  " << word1 << " + " << word2;
        if (culprit != nullptr)
            cout << " = " << culprit->getNationality();
        cout << "  ->  " << culpritRole << " is the Culprit!\n";
        cout << "Now accuse the right suspect (menu option 5).\n";
    }
}

const Character* GameEngine::findCulprit() const
{
    for (int i = 0; i < peopleCount; i++)
        if (people[i]->isCulpritPerson())
            return people[i];
    return nullptr;
}

void GameEngine::accuseSuspect()
{
    // list only the people who can be accused (the victim cannot)
    Character* candidates[TOTAL_PEOPLE];
    int candidateCount = 0;
    cout << "\n====== Accuse a Suspect ======\n";
    for (int i = 0; i < peopleCount; i++)
    {
        if (people[i]->canBeAccused())           // polymorphic check
        {
            candidates[candidateCount] = people[i];
            candidateCount++;
            cout << "[" << candidateCount << "] " << people[i]->getName()
                 << " (" << people[i]->getRole() << ")\n";
        }
    }
    cout << "==============================\n";

    int pick = readNumber("Accuse: ", 1, candidateCount) - 1;
    Character* accused = candidates[pick];
    if (!askYesNo("Accuse " + accused->getName() + "? (Y/N): "))
    {
        cout << "Going back to the game menu.\n";
        return;
    }

    detective.useTurn();
    if (accused->isCulpritPerson())
    {
        cout << "\n" << accused->getName() << " is the culprit!\n";
        state = GameState::Won;
    }
    else
    {
        throw WrongAccusationException(accused->getName() + " is innocent!");
    }
}

void GameEngine::quitGame()
{
    if (askYesNo("Quit this game and go back to the main menu? (Y/N): "))
    {
        cout << "Game abandoned. No score was saved.\n";
        state = GameState::Menu;
    }
}

// ---------------------- ending a game ----------------------

// Lose when credibility hits zero or all turns are used up
void GameEngine::checkEndConditions()
{
    if (state != GameState::Playing)
        return;
    if (detective.getCredibility() <= 0 || detective.getTurns() >= maxTurns)
        state = GameState::Lost;
}

// Shows WIN/LOSE, saves the score, clears the screen, back to Main Menu
void GameEngine::finishGame()
{
    bool won = (state == GameState::Won);
    int turnsLeft = maxTurns - detective.getTurns();
    if (turnsLeft < 0)
        turnsLeft = 0;
    const Character* culprit = findCulprit();
    string culpritName = (culprit != nullptr) ? culprit->getName() : "Unknown";

    cout << "\n========================================================\n";
    cout << "  " << detective.getName() << (won ? " WIN!" : " LOSE!") << "\n";
    cout << "  Final credibility: " << detective.getCredibility()
         << "  ||  Turns used: " << detective.getTurns()
         << "  ||  Culprit: " << culpritRole << " " << culpritName << "\n";
    if (!won)
        cout << "  " << (detective.getCredibility() <= 0 ? "Your credibility ran out."
                                                          : "You ran out of turns.") << "\n";
    cout << "========================================================\n";

    state = GameState::Menu;           // set first, so even a file error returns to the menu
    if (scoreBoard != nullptr)
        scoreBoard->addScore(detective.getName(), won, detective.getCredibility(),
                             turnsLeft, culpritRole);

    waitForEnter();
    clearScreen();
}

// ---------------------- one step of the game loop ----------------------

// Called again and again from main(). Each call shows one screen and handles
// one choice. Returns false when the player exits the program.
bool GameEngine::runOneStep()
{
    // The game just ended on the previous step
    if (state == GameState::Won || state == GameState::Lost)
    {
        finishGame();
        return true;
    }

    if (state == GameState::Exit)
        return false;

    // ---------------- MAIN MENU ----------------
    if (state == GameState::Menu)
    {
        showMainMenu();
        int number = readNumber("Choice: ", 1, 5);
        switch (static_cast<MenuChoice>(number))
        {
        case MenuChoice::NewGame:
            startNewGame();
            break;
        case MenuChoice::LeaderBoard:
            if (scoreBoard == nullptr)
                throw FileException("No score board is connected.");
            scoreBoard->displayAll();
            break;
        case MenuChoice::About:
            showTextFile("about.txt", "About");
            break;
        case MenuChoice::Rules:
            showTextFile("rules.txt", "Rules");
            break;
        case MenuChoice::Exit:
            cout << "Goodbye, Detective!\n";
            state = GameState::Exit;
            return false;
        }
        return true;
    }

    // ---------------- PLAYING ----------------
    showStatus();

    // A wrong word was typed last time: ask for it again (Module 14)
    if (retryPending)
    {
        retryPending = false;
        cout << "\nTry again. ";
        attemptWord(retryRow);
        checkEndConditions();
        return true;
    }

    cout << "\n--- TURN " << (detective.getTurns() + 1) << " ---\n";
    showGameMenu();
    int choice = readNumber("Choice: ", 1, 6);
    switch (choice)
    {
    case 1: visitLocation();   break;
    case 2: interviewPerson(); break;
    case 3: viewBoard();       return true;      // free action, nothing else to check
    case 4: formWord();        break;
    case 5: accuseSuspect();   break;
    case 6: quitGame();        return true;
    }
    checkEndConditions();
    return true;
}

// Called by main() whenever any GameException reaches it.
// Shows the message and, while playing, takes credibility away.
void GameEngine::handleException(const GameException& error)
{
    cout << "\n[" << error.getTitle() << "] " << error.getMessage() << "\n";

    if (error.shouldStopGame())
    {
        state = GameState::Exit;
        return;
    }

    if (state == GameState::Playing)
    {
        if (error.getPenaltyKind() == PenaltyKind::WrongTurn)
        {
            detective.loseCredibility(wrongTurnPenalty);
            cout << "Wrong turn: credibility -" << wrongTurnPenalty << "\n";
        }
        else if (error.getPenaltyKind() == PenaltyKind::WrongWord)
        {
            detective.loseCredibility(wrongWordPenalty);
            cout << "Wrong word: credibility -" << wrongWordPenalty << "\n";
        }
        checkEndConditions();      // the penalty may have ended the game
    }
}
