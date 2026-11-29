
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
        return false;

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

// Reads a data file: skips blank lines and the first non-empty header line.
// Counts every data line, including extra lines beyond the array capacity.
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
            headerSkipped = true;
            continue;
        }

        if (count < maxLines)
            lines[count] = line;

        count++;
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
    in >> tile.tileLetter;
    tile.tileLetter = toUpperChar(tile.tileLetter);
    tile.filled = true;
    return in;
}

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
    in >> location.locName;
    return in;
}

// ============================================================================
//  MODULE 3 / 9 : CHARACTER CLASSES
// ============================================================================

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

Character::~Character()
{
}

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
    : Suspect(name, role, nation, letter, position),
    BusinessRelations(name, role, nation, letter, position)
{
}

void Partner::display() const
{
    cout << characterRole << ": " << characterName << ", " << nationality
        << " business partner of the owner." << endl;
}

PA::PA(const string& name, const string& nation, char letter, int position)
    : Suspect(name, "PA", nation, letter, position),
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

TileRack::TileRack(const TileRack& other) : slots(other.slots), tileCount(other.tileCount)
{
}

TileRack& TileRack::operator=(const TileRack& other)
{
    if (this != &other)
    {
        slots = other.slots;
        tileCount = other.tileCount;
    }
    return *this;
}

TileRack::~TileRack()
{
}

void TileRack::addTile(char letter)
{
    if (isFull())
        throw RackFullException("The rack is full - no space for letter " + string(1, letter) + ".");
    slots[tileCount] = Tile(toUpperChar(letter), true);
    tileCount++;
}

void TileRack::removeTile(char letter)
{
    if (isEmpty())
        throw RackEmptyException("The rack is empty - nothing to remove.");

    for (int i = 0; i < tileCount; i++)
    {
        if (slots[i] == Tile(letter, true))
        {
            for (int j = i; j < tileCount - 1; j++)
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
            if (i < tileCount - 1)
                cout << "| ";
        }
        else
            cout << slots[i].tileLetter << " ";
    }
}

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
            if (i < rack.tileCount - 1)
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
        credibility = 0;
}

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

Cottage::~Cottage()
{
}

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

void Scrabble::setTargetWords(const string& word1, const string& word2)
{
    if ((int)word1.size() != WORD1_LENGTH || (int)word2.size() != WORD2_LENGTH)
        throw FileException("clue.txt is corrupted: Word_1 needs 7 letters and Word_2 needs 8 letters.");

    targetWord1 = toUpperText(word1);
    targetWord2 = toUpperText(word2);
    row1 = DynamicArray<Tile>(WORD1_LENGTH);
    row2 = DynamicArray<Tile>(WORD2_LENGTH);
    pendingGuess = "";
}

void Scrabble::placeClue(const Clue& clue)
{
    DynamicArray<Tile>& row = getRow(clue.clueRow);
    const string& target = getTarget(clue.clueRow);
    int index = clue.cluePosition - 1;

    if (index < 0 || index >= row.size() || index >= (int)target.size())
        throw InvalidPositionException("Position " + to_string(clue.cluePosition) +
            " does not exist on this row.");

    if (row[index].filled)
        throw SlotFilledException("Slot " + to_string(clue.cluePosition) + " is already filled.");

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

string Scrabble::revealRow(WordRow row) const
{
    const DynamicArray<Tile>& slots = getRow(row);
    string word = "";
    for (int i = 0; i < slots.size(); i++)
        word += slots[i].filled ? slots[i].tileLetter : '_';
    return word;
}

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

string LeaderScoreBoard::todayDate()
{
    time_t now = time(0);
    tm timeInfo;
#ifdef _WIN32
    localtime_s(&timeInfo, &now);
#else
    localtime_r(&now, &timeInfo);
#endif
    string day = to_string(timeInfo.tm_mday);
    string month = to_string(timeInfo.tm_mon + 1);
    string year = to_string(timeInfo.tm_year % 100);
    if (day.size() < 2)   day = "0" + day;
    if (month.size() < 2) month = "0" + month;
    if (year.size() < 2)  year = "0" + year;
    return day + "-" + month + "-" + year;
}

void LeaderScoreBoard::addScore(const string& detectiveName, bool won, int credibilityLeft,
    int turnsLeft, const string& culpritRole)
{
    ofstream file(fileName.c_str(), ios::app);
    if (!file)
        throw FileException("Could not write to " + fileName +
            " (does the 'leader' folder exist next to the program?)");

    string turnsText = to_string(turnsLeft);
    if (turnsText.size() < 2)
        turnsText = "0" + turnsText;

    string roleText = culpritRole;
    for (int i = 0; i < (int)roleText.size(); i++)
        if (roleText[i] == ' ')
            roleText[i] = '_';

    file << detectiveName << "|" << (won ? "WIN" : "LOSE") << "|" << credibilityLeft
        << "|" << turnsText << "|" << roleText << "|" << todayDate() << "\n";
    file.close();
}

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

GameEngine* GameEngine::instance = nullptr;

GameEngine* GameEngine::getInstance()
{
    if (instance == nullptr)
        instance = new GameEngine();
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
    srand((unsigned)time(0));
}

GameEngine::~GameEngine()
{
    clearPeople();
}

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
                    value = -value;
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
        cout << "[Warning] " << problem.getMessage() << " Using the default rules.\n";
        maxTurns = DEFAULT_MAX_TURNS;
        startingCredibility = DEFAULT_START_CREDIBILITY;
        wrongTurnPenalty = DEFAULT_TURN_PENALTY;
        wrongWordPenalty = DEFAULT_WORD_PENALTY;
    }
}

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

Character* GameEngine::createCharacter(const string& name, const string& role,
    const string& nation, char letter, int position) const
{
    string cleanRole = prettyName(role);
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

void GameEngine::loadCharacters(const string& fileName, int profileIndex)
{
    string lines[TOTAL_PEOPLE];
    int count = readDataLines(fileName, lines, TOTAL_PEOPLE);
    if (count != TOTAL_PEOPLE)
        throw FileException(fileName + " is corrupted: it must have exactly 8 characters.");

    Character** fresh = new Character * [TOTAL_PEOPLE];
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
            if (prettyName(fields[1]) == prettyName(culpritRole))
                fresh[i]->setCulprit(true);
        }
    }
    catch (...)
    {
        for (int i = 0; i < TOTAL_PEOPLE; i++)
            delete fresh[i];
        delete[] fresh;
        throw;
    }

    clearPeople();
    people = fresh;
    peopleCount = TOTAL_PEOPLE;
}

// ============================================================================
// UPDATED DETECTIVE NAME VALIDATION
// ============================================================================

string GameEngine::askDetectiveName() const
{
    while (true)
    {
        try
        {
            cout << "Enter detective name (maximum 14 characters, use _ or . instead of spaces): ";

            string name = readLine();

            if (name.empty())
                throw InvalidInputException("The name cannot be empty.");

            if (name.size() > 14)
                throw InvalidInputException("The name cannot exceed 14 characters.");

            if (name.find_first_of(" \t") != string::npos)
                throw InvalidInputException("The name cannot contain spaces or tabs. Use _ or . instead.");

            if (name.find('|') != string::npos)
                throw InvalidInputException("The name cannot contain the | symbol.");

            return name;
        }
        catch (const InvalidInputException& problem)
        {
            cout << "[" << problem.getTitle() << "] "
                << problem.getMessage() << "\n";
        }
    }
}

// ---------------------- starting a game ----------------------

void GameEngine::startNewGame()
{
    cout << "\n==============================================\n";
    cout << "          THE LOCKER HEIST - NEW GAME\n";
    cout << "==============================================\n";

    loadRules();
    string roles[TOTAL_PROFILES], firstWords[TOTAL_PROFILES], secondWords[TOTAL_PROFILES];
    readClueFile(roles, firstWords, secondWords);

    int profile = rand() % TOTAL_PROFILES;
    culpritRole = roles[profile];
    word1 = firstWords[profile];
    word2 = secondWords[profile];

    cottage.loadLocations("locations.txt", profile);
    loadCharacters("characters.txt", profile);

    string name = askDetectiveName();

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
        cout << combinedRack;
    cout << "\n" << scrabble;
}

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

void GameEngine::collectClue(const Clue& clue)
{
    detective.storeClue(clue);
    scrabble.placeClue(clue);
    refreshCombinedRack();
    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition
        << " of Word " << (int)clue.clueRow << ".\nLetter has been placed.\n";
}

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
            return;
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
            return;
        }
        detective.useTurn();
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
        person->display();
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
    cin >> scrabble;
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
        retryPending = true;
        retryRow = row;
        throw InvalidWordException("\"" + guess + "\" is not the correct word.");
    }
}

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
    Character* candidates[TOTAL_PEOPLE];
    int candidateCount = 0;
    cout << "\n====== Accuse a Suspect ======\n";
    for (int i = 0; i < peopleCount; i++)
    {
        if (people[i]->canBeAccused())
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

void GameEngine::checkEndConditions()
{
    if (state != GameState::Playing)
        return;
    if (detective.getCredibility() <= 0 || detective.getTurns() >= maxTurns)
        state = GameState::Lost;
}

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

    state = GameState::Menu;
    if (scoreBoard != nullptr)
        scoreBoard->addScore(detective.getName(), won, detective.getCredibility(),
            turnsLeft, culpritRole);

    waitForEnter();
    clearScreen();
}

// ---------------------- one step of the game loop ----------------------

bool GameEngine::runOneStep()
{
    if (state == GameState::Won || state == GameState::Lost)
    {
        finishGame();
        return true;
    }

    if (state == GameState::Exit)
        return false;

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

    showStatus();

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
    case 3: viewBoard();       return true;
    case 4: formWord();        break;
    case 5: accuseSuspect();   break;
    case 6: quitGame();        return true;
    }
    checkEndConditions();
    return true;
}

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
        checkEndConditions();
    }
}
