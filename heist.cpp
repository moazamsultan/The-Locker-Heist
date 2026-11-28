// =====================================================================
//  THE LOCKER HEIST - A Detective Game backed by Principles of OOP
//  File: heist.cpp  (Implementation / Definitions)
// =====================================================================
#define _CRT_SECURE_NO_WARNINGS
#include "heist.h"
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cctype>

// =====================================================================
//  HELPER FUNCTIONS
// =====================================================================

// Reads a whole line and converts it to a positive integer.
// Returns -1 if the input is empty or not a number.
int readInt(const string& prompt)
{
    cout << prompt;
    string line;
    if (!getline(cin, line))
        return -1;
    line = trim(line);
    if (line.empty() || line.length() > 6)
        return -1;
    int value = 0;
    for (size_t i = 0; i < line.length(); i++)
    {
        if (line[i] < '0' || line[i] > '9')
            return -1;
        value = value * 10 + (line[i] - '0');
    }
    return value;
}

// Keeps asking until the user types Y or N
char readYesNo(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            return 'N';
        line = trim(line);
        if (line.length() == 1)
        {
            char c = line[0];
            if (c == 'y' || c == 'Y') return 'Y';
            if (c == 'n' || c == 'N') return 'N';
        }
        cout << "Please enter Y or N.\n";
    }
}

// Splits a line on a delimiter into parts[] (no STL containers used)
int splitLine(const string& line, char delim, string parts[], int maxParts)
{
    int count = 0;
    string current = "";
    for (size_t i = 0; i < line.length(); i++)
    {
        if (line[i] == delim)
        {
            if (count < maxParts)
                parts[count] = trim(current);
            count++;
            current = "";
        }
        else
        {
            current += line[i];
        }
    }
    if (count < maxParts)
        parts[count] = trim(current);
    count++;
    return count;
}

string toUpper(const string& s)
{
    string result = s;
    for (size_t i = 0; i < result.length(); i++)
        if (result[i] >= 'a' && result[i] <= 'z')
            result[i] = result[i] - 'a' + 'A';
    return result;
}

string trim(const string& s)
{
    int start = 0;
    int end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' ||
                            s[start] == '\r' || s[start] == '\n'))
        start++;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' ||
                            s[end] == '\r' || s[end] == '\n'))
        end--;
    return s.substr(start, end - start + 1);
}

void clearScreen()
{
    system("cls");
}

// Replaces spaces with underscores (e.g. "Partner 2" -> "Partner_2")
static string noSpaces(const string& s)
{
    string result = s;
    for (size_t i = 0; i < result.length(); i++)
        if (result[i] == ' ')
            result[i] = '_';
    return result;
}

// =====================================================================
//  STRUCT: Tile
// =====================================================================
Tile::Tile() : tileLetter(' '), filled(false) {}

Tile::Tile(char letter, bool isFilled) : tileLetter(letter), filled(isFilled) {}

bool Tile::operator==(const Tile& other) const
{
    return toupper(tileLetter) == toupper(other.tileLetter);
}

bool Tile::operator!=(const Tile& other) const
{
    return !(*this == other);
}

ostream& operator<<(ostream& out, const Tile& tile)
{
    out << "[" << (tile.filled ? tile.tileLetter : ' ') << "]";
    return out;
}

istream& operator>>(istream& in, Tile& tile)
{
    char c;
    in >> c;
    tile.tileLetter = (char)toupper(c);
    tile.filled = true;
    return in;
}

// =====================================================================
//  STRUCT: Clue
// =====================================================================
Clue::Clue() : clueLetter(' '), cluePosition(0), clueRow(WORD_1) {}

Clue::Clue(char letter, int position, WordRow row)
    : clueLetter(letter), cluePosition(position), clueRow(row) {}

// =====================================================================
//  STRUCT: Location
// =====================================================================
Location::Location()
    : locName(""), letterClueLoc(' '), boardPosLoc(0),
      locRow(WORD_1), locSearchFlag(false) {}

Location::Location(const string& name, char letter, int position)
    : locName(name), letterClueLoc(letter), boardPosLoc(position),
      locRow(WORD_1), locSearchFlag(false) {}

Clue Location::getClue() const
{
    return Clue(letterClueLoc, boardPosLoc, locRow);
}

ostream& operator<<(ostream& out, const Location& loc)
{
    out << loc.locName << " -- " << (loc.locSearchFlag ? "Searched" : "NOT Searched");
    return out;
}

istream& operator>>(istream& in, Location& loc)
{
    in >> loc.locName;
    return in;
}

// =====================================================================
//  EXCEPTIONS
// =====================================================================
GameException::GameException(const string& msg) : message(msg) {}
GameException::~GameException() {}
string GameException::what() const { return "[Game Error] " + message; }

InvalidInputException::InvalidInputException(const string& msg) : GameException(msg) {}
string InvalidInputException::what() const { return "[Invalid Input] " + message; }

InvalidPositionException::InvalidPositionException(const string& msg) : GameException(msg) {}
string InvalidPositionException::what() const { return "[Invalid Position] " + message; }

SlotFilledException::SlotFilledException(const string& msg) : GameException(msg) {}
string SlotFilledException::what() const { return "[Slot Filled] " + message; }

RackFullException::RackFullException(const string& msg) : GameException(msg) {}
string RackFullException::what() const { return "[Rack Full] " + message; }

RackEmptyException::RackEmptyException(const string& msg) : GameException(msg) {}
string RackEmptyException::what() const { return "[Rack Empty] " + message; }

InvalidWordException::InvalidWordException(const string& msg) : GameException(msg) {}
string InvalidWordException::what() const { return "[Invalid Word] " + message; }

AccessDeniedException::AccessDeniedException(const string& msg) : GameException(msg) {}
string AccessDeniedException::what() const { return "[Access Denied] " + message; }

FileException::FileException(const string& msg) : GameException(msg) {}
string FileException::what() const { return "[File Error] " + message; }

// =====================================================================
//  CLASS: TileRack
// =====================================================================
TileRack::TileRack(int maxSize) : tiles(maxSize), maxTiles(maxSize)
{
    // Earlier raw DMA logic:
    // maxTiles = maxSize; count = 0;
    // tiles = new Tile[maxTiles];
}

TileRack::TileRack(const TileRack& other)
    : tiles(other.tiles), maxTiles(other.maxTiles)
{
    // Earlier raw DMA deep copy:
    // tiles = new Tile[maxTiles];
    // for (int i = 0; i < count; i++) tiles[i] = other.tiles[i];
}

TileRack& TileRack::operator=(const TileRack& other)
{
    if (this != &other)
    {
        tiles = other.tiles;      // DynamicArray performs the deep copy
        maxTiles = other.maxTiles;
    }
    return *this;
}

TileRack::~TileRack()
{
    // Earlier raw DMA logic: delete[] tiles;
    // DynamicArray frees its own memory.
}

void TileRack::addTile(const Tile& tile)
{
    if (isFull())
        throw RackFullException("Cannot add letter, the rack already has "
                                + to_string(maxTiles) + " letters.");
    tiles.push(tile);
}

void TileRack::addLetter(char letter)
{
    addTile(Tile(letter, true));
}

char TileRack::removeLetter()
{
    if (isEmpty())
        throw RackEmptyException("No letter to remove.");
    char c = tiles[tiles.getSize() - 1].tileLetter;
    tiles.pop();
    return c;
}

int TileRack::getCount() const { return tiles.getSize(); }
int TileRack::getMaxTiles() const { return maxTiles; }
bool TileRack::isFull() const { return tiles.getSize() >= maxTiles; }
bool TileRack::isEmpty() const { return tiles.getSize() == 0; }

bool TileRack::hasLetter(char letter) const
{
    Tile t(letter, true);
    for (int i = 0; i < tiles.getSize(); i++)
        if (tiles[i] == t)
            return true;
    return false;
}

void TileRack::display() const
{
    if (isEmpty())
    {
        cout << "(empty)";
        return;
    }
    for (int i = 0; i < tiles.getSize(); i++)
        cout << tiles[i] << " ";
}

void TileRack::clear() { tiles.clear(); }

// Merges two racks with one space tile in between
TileRack TileRack::operator+(const TileRack& other) const
{
    TileRack merged(maxTiles + other.maxTiles + 1);
    for (int i = 0; i < tiles.getSize(); i++)
        merged.addTile(tiles[i]);
    merged.addTile(Tile(' ', true));
    for (int i = 0; i < other.tiles.getSize(); i++)
        merged.addTile(other.tiles[i]);
    return merged;
}

// =====================================================================
//  CLASS: Scrabble
// =====================================================================
Scrabble::Scrabble()
{
    // Earlier raw jagged DMA logic:
    // board = new Tile*[ROWS];
    // board[0] = new Tile[WORD1_LEN];
    // board[1] = new Tile[WORD2_LEN];
    board = new DynamicArray<Tile>[ROWS];
    board[WORD_1] = DynamicArray<Tile>(WORD1_LEN);
    board[WORD_2] = DynamicArray<Tile>(WORD2_LEN);
    reset();
    targetWords[WORD_1] = "";
    targetWords[WORD_2] = "";
}

Scrabble::Scrabble(const Scrabble& other)
{
    board = new DynamicArray<Tile>[ROWS];
    for (int r = 0; r < ROWS; r++)
    {
        board[r] = other.board[r];          // deep copy of each row
        targetWords[r] = other.targetWords[r];
        solved[r] = other.solved[r];
    }
}

Scrabble& Scrabble::operator=(const Scrabble& other)
{
    if (this != &other)
    {
        for (int r = 0; r < ROWS; r++)
        {
            board[r] = other.board[r];
            targetWords[r] = other.targetWords[r];
            solved[r] = other.solved[r];
        }
    }
    return *this;
}

Scrabble::~Scrabble()
{
    // Earlier raw DMA logic:
    // for (int r = 0; r < ROWS; r++) delete[] board[r];
    // delete[] board;
    delete[] board;
    board = nullptr;
}

int Scrabble::rowLength(WordRow row) const
{
    return (row == WORD_1) ? WORD1_LEN : WORD2_LEN;
}

void Scrabble::loadWords(const string& word1, const string& word2)
{
    if ((int)word1.length() != WORD1_LEN || (int)word2.length() != WORD2_LEN)
        throw FileException("clue.txt words must have 7 and 8 letters.");
    targetWords[WORD_1] = toUpper(word1);
    targetWords[WORD_2] = toUpper(word2);
    reset();
}

void Scrabble::reset()
{
    for (int r = 0; r < ROWS; r++)
    {
        board[r].fill(Tile());
        solved[r] = false;
    }
}

void Scrabble::placeLetter(const Clue& clue)
{
    int len = rowLength(clue.clueRow);
    if (clue.cluePosition < 1 || clue.cluePosition > len)
        throw InvalidPositionException("Position " + to_string(clue.cluePosition)
                                       + " does not exist in Word "
                                       + to_string(clue.clueRow + 1) + ".");
    Tile& slot = board[clue.clueRow][clue.cluePosition - 1];
    if (slot.filled)
        throw SlotFilledException("Position " + to_string(clue.cluePosition)
                                  + " of Word " + to_string(clue.clueRow + 1)
                                  + " is already filled.");
    slot.tileLetter = clue.clueLetter;
    slot.filled = true;
}

bool Scrabble::isRowComplete(WordRow row) const
{
    for (int i = 0; i < rowLength(row); i++)
        if (!board[row][i].filled)
            return false;
    return true;
}

string Scrabble::getRowLetters(WordRow row) const
{
    string s = "";
    for (int i = 0; i < rowLength(row); i++)
        s += board[row][i].filled ? board[row][i].tileLetter : '_';
    return s;
}

// Compares the typed word with the target word letter by letter
// using the overloaded Tile::operator==
bool Scrabble::checkWord(WordRow row, const string& guess)
{
    if (!isRowComplete(row))
        throw InvalidWordException("Word " + to_string(row + 1)
                                   + " is not complete yet.");
    string g = toUpper(trim(guess));
    if ((int)g.length() != rowLength(row))
        throw InvalidWordException("Word " + to_string(row + 1) + " must have "
                                   + to_string(rowLength(row)) + " letters.");
    for (int i = 0; i < rowLength(row); i++)
    {
        Tile typed(g[i], true);
        Tile target(targetWords[row][i], true);
        if (typed != target)
            return false;
    }
    solved[row] = true;
    return true;
}

bool Scrabble::isSolved(WordRow row) const { return solved[row]; }
bool Scrabble::bothSolved() const { return solved[WORD_1] && solved[WORD_2]; }

string Scrabble::getTargetWord(WordRow row) const { return targetWords[row]; }

void Scrabble::displayRow(WordRow row) const
{
    cout << "  Word " << (row + 1) << ": ";
    for (int i = 0; i < rowLength(row); i++)
        cout << board[row][i] << " ";
    if (solved[row])
        cout << " -> SOLVED";
    else if (isRowComplete(row))
        cout << " -> COMPLETE";
    cout << "\n";
}

void Scrabble::display() const
{
    cout << "Scrabble:\n";
    displayRow(WORD_1);
    displayRow(WORD_2);
}

ostream& operator<<(ostream& out, const Scrabble& sc)
{
    out << "Word 1: " << sc.getRowLetters(WORD_1)
        << " | Word 2: " << sc.getRowLetters(WORD_2);
    return out;
}

// Reads: row(1/2) letter position  -> places it on the board
istream& operator>>(istream& in, Scrabble& sc)
{
    int row, pos;
    char letter;
    in >> row >> letter >> pos;
    if (row != 1 && row != 2)
        throw InvalidPositionException("Row must be 1 or 2.");
    sc.placeLetter(Clue((char)toupper(letter), pos, (row == 1) ? WORD_1 : WORD_2));
    return in;
}

// =====================================================================
//  CLASS: Cottage
// =====================================================================
Cottage::Cottage() : locations(LOCATION_COUNT)
{
    // Earlier raw DMA logic:
    // locations = new Location[LOCATION_COUNT];
}

Cottage::Cottage(const Cottage& other) : locations(other.locations)
{
    // Earlier raw DMA deep copy:
    // locations = new Location[LOCATION_COUNT];
    // for (int i = 0; i < LOCATION_COUNT; i++) locations[i] = other.locations[i];
}

Cottage& Cottage::operator=(const Cottage& other)
{
    if (this != &other)
        locations = other.locations;   // deep copy via DynamicArray
    return *this;
}

Cottage::~Cottage()
{
    // Earlier raw DMA logic: delete[] locations;
    // DynamicArray<Location> releases the location array itself.
}

void Cottage::addLocation(const Location& loc)
{
    if (locations.getSize() >= LOCATION_COUNT)
        throw GameException("Cottage already has 7 locations.");
    locations.push(loc);
}

void Cottage::clear() { locations.clear(); }

int Cottage::getLocationCount() const { return locations.getSize(); }

bool Cottage::isSearched(int index) const
{
    return locations[index].locSearchFlag;
}

Clue Cottage::searchLocation(int index)
{
    if (index < 0 || index >= locations.getSize())
        throw InvalidPositionException("Location number must be between 1 and "
                                       + to_string(locations.getSize()) + ".");
    locations[index].locSearchFlag = true;
    return locations[index].getClue();
}

const Location& Cottage::getLocation(int index) const
{
    if (index < 0 || index >= locations.getSize())
        throw InvalidPositionException("Invalid location number.");
    return locations[index];
}

void Cottage::displayLocations() const
{
    cout << "\n====== Location Menu ======\n";
    for (int i = 0; i < locations.getSize(); i++)
        cout << "[" << (i + 1) << "] " << locations[i] << "\n";
    cout << "===========================\n";
}

// =====================================================================
//  CLASS: Character (abstract)
// =====================================================================
Character::Character(const string& name, const string& role, const string& nat)
    : characterName(name), characterRole(role), nationality(nat), isCulprit(false) {}

Character::~Character() {}

int Character::requiredCredibility() const { return 0; }

Clue Character::getClue() const
{
    throw GameException(characterName + " has no clue to give.");
}

string Character::getName() const { return characterName; }
string Character::getRole() const { return characterRole; }
string Character::getNationality() const { return nationality; }
bool Character::getIsCulprit() const { return isCulprit; }
void Character::setName(const string& name) { characterName = name; }

ostream& operator<<(ostream& out, const Character& ch)
{
    out << ch.characterName << " (" << ch.characterRole << ")";
    return out;
}

istream& operator>>(istream& in, Character& ch)
{
    in >> ch.characterName >> ch.characterRole >> ch.nationality;
    return in;
}

// =====================================================================
//  CLASS: Detective
// =====================================================================
Detective::Detective(const string& name, int startCred)
    : Character(name, "Detective", "Malay"),
      credibility(startCred), turns(0), solvedWords(0) {}

Detective::~Detective() {}

void Detective::display() const
{
    cout << "Detective " << characterName << " | Credibility: " << credibility
         << " | Turns used: " << turns << "\n";
}

int Detective::getCredibility() const { return credibility; }
int Detective::getTurns() const { return turns; }
int Detective::getSolvedWords() const { return solvedWords; }

void Detective::loseCredibility(int amount)
{
    credibility -= amount;
    if (credibility < 0)
        credibility = 0;
}

void Detective::useTurn() { turns++; }
void Detective::addSolvedWord() { solvedWords++; }

void Detective::reset(const string& name, int startCred)
{
    characterName = name;
    credibility = startCred;
    turns = 0;
    solvedWords = 0;
}

// =====================================================================
//  CLASS: Victim
// =====================================================================
Victim::Victim(const string& name, const string& nat, char letter, int pos)
    : Character(name, "Victim", nat),
      clueRowChar(WORD_2), letterClueChar(letter), boardPosChar(pos) {}

Victim::~Victim() {}

void Victim::display() const
{
    cout << characterName << " (Victim - " << nationality << " Business Owner)";
}

int Victim::requiredCredibility() const { return 80; }

Clue Victim::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

// =====================================================================
//  CLASS: Suspect and its categories
// =====================================================================
Suspect::Suspect(const string& name, const string& role, const string& nat,
                 char letter, int pos)
    : Character(name, role, nat),
      clueRowChar(WORD_2), letterClueChar(letter), boardPosChar(pos) {}

Suspect::~Suspect() {}

Clue Suspect::getClue() const
{
    return Clue(letterClueChar, boardPosChar, clueRowChar);
}

BusinessRelations::BusinessRelations(const string& name, const string& role,
                                     const string& nat, char letter, int pos)
    : Suspect(name, role, nat, letter, pos) {}
BusinessRelations::~BusinessRelations() {}
string BusinessRelations::getCategory() const { return "Business Relation"; }

HouseHelp::HouseHelp(const string& name, const string& role, const string& nat,
                     char letter, int pos)
    : Suspect(name, role, nat, letter, pos) {}
HouseHelp::~HouseHelp() {}
string HouseHelp::getCategory() const { return "House Help"; }
int HouseHelp::requiredCredibility() const { return 0; }

CloseRelations::CloseRelations(const string& name, const string& role,
                               const string& nat, char letter, int pos)
    : Suspect(name, role, nat, letter, pos) {}
CloseRelations::~CloseRelations() {}
string CloseRelations::getCategory() const { return "Close Relation"; }

// ----- Partner -----
Partner::Partner(const string& name, const string& role, const string& nat,
                 char letter, int pos)
    : Suspect(name, role, nat, letter, pos),
      BusinessRelations(name, role, nat, letter, pos) {}
Partner::~Partner() {}
void Partner::display() const
{
    cout << characterName << " (" << characterRole << " - " << nationality
         << " Business Partner)";
}
int Partner::requiredCredibility() const { return 50; }

// ----- Cook / Guard / Servant -----
Cook::Cook(const string& name, const string& nat, char letter, int pos)
    : HouseHelp(name, "Cook", nat, letter, pos) {}
Cook::~Cook() {}
void Cook::display() const
{
    cout << characterName << " (Cook - " << nationality << " House Help)";
}

Guard::Guard(const string& name, const string& nat, char letter, int pos)
    : HouseHelp(name, "Guard", nat, letter, pos) {}
Guard::~Guard() {}
void Guard::display() const
{
    cout << characterName << " (Guard - " << nationality << " House Help)";
}

Servant::Servant(const string& name, const string& nat, char letter, int pos)
    : HouseHelp(name, "Servant", nat, letter, pos) {}
Servant::~Servant() {}
void Servant::display() const
{
    cout << characterName << " (Servant - " << nationality << " House Help)";
}

// ----- Child -----
Child::Child(const string& name, const string& nat, char letter, int pos)
    : Suspect(name, "Child", nat, letter, pos),
      CloseRelations(name, "Child", nat, letter, pos) {}
Child::~Child() {}
void Child::display() const
{
    cout << characterName << " (Owner's Child - " << nationality
         << ", aged 15-19, panicked)";
}
int Child::requiredCredibility() const { return 75; }

// ----- PA (diamond: the most derived class constructs virtual base Suspect) -----
PA::PA(const string& name, const string& nat, char letter, int pos)
    : Suspect(name, "PA", nat, letter, pos),
      BusinessRelations(name, "PA", nat, letter, pos),
      CloseRelations(name, "PA", nat, letter, pos) {}
PA::~PA() {}
void PA::display() const
{
    cout << characterName << " (PA - " << nationality
         << ", Bestie/Right-hand of Owner)";
}
int PA::requiredCredibility() const { return 35; }
string PA::getCategory() const { return "Business & Close Relation"; }

// =====================================================================
//  CLASS: LeaderBoard
// =====================================================================
LeaderBoard::LeaderBoard(const string& file) : fileName(file) {}

void LeaderBoard::addScore(const string& detective, bool won, int credibility,
                           int turnsLeft, const string& culprit)
{
    // Create file with header if it does not exist yet
    ifstream check(fileName);
    bool exists = check.is_open();
    check.close();

    ofstream out(fileName, ios::app);
    if (!out)
        throw FileException("Unable to open " + fileName + " for writing.");
    if (!exists)
        out << "Detective|Result|Credibility|Turns_Left|Culprit|Date\n";

    time_t now = time(0);
    tm* t = localtime(&now);
    char date[16];
    strftime(date, sizeof(date), "%d-%m-%y", t);

    out << detective << "|" << (won ? "WIN" : "LOSE") << "|" << credibility << "|"
        << (turnsLeft < 10 ? "0" : "") << turnsLeft << "|" << noSpaces(culprit)
        << "|" << date << "\n";
    out.close();
}

void LeaderBoard::display() const
{
    ifstream in(fileName);
    if (!in)
        throw FileException(fileName + " not found. Play a game first.");

    string line;
    string parts[6];
    bool header = true;
    cout << "\n=============== LEADER / SCORE BOARD ===============\n";
    while (getline(in, line))
    {
        line = trim(line);
        if (line.empty())
            continue;
        int n = splitLine(line, '|', parts, 6);
        if (n != 6)
            throw FileException(fileName + " is corrupted.");
        cout << parts[0];
        for (int i = (int)parts[0].length(); i < 16; i++) cout << ' ';
        cout << parts[1];
        for (int i = (int)parts[1].length(); i < 8; i++) cout << ' ';
        cout << parts[2];
        for (int i = (int)parts[2].length(); i < 13; i++) cout << ' ';
        cout << parts[3];
        for (int i = (int)parts[3].length(); i < 12; i++) cout << ' ';
        cout << parts[4];
        for (int i = (int)parts[4].length(); i < 12; i++) cout << ' ';
        cout << parts[5] << "\n";
        if (header)
        {
            cout << "----------------------------------------------------------------------\n";
            header = false;
        }
    }
    cout << "====================================================\n";
}

// =====================================================================
//  CLASS: GameEngine (Singleton)
// =====================================================================
GameEngine* GameEngine::instance = nullptr;

GameEngine::GameEngine()
    : detective("Detective", 100), cottage(), scrabble(),
      rackWord1(7), rackWord2(8), leaderBoard(nullptr),
      peopleCount(0), culpritIndex(-1), profileIndex(-1), culpritRole(""),
      state(MENU), maxTurns(25), startCredibility(100),
      wrongTurnPenalty(5), wrongWordPenalty(10)
{
    for (int i = 0; i < 8; i++)
    {
        people[i] = nullptr;
        interviewed[i] = false;
    }
}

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

GameEngine::~GameEngine()
{
    freePeople();
}

void GameEngine::freePeople()
{
    for (int i = 0; i < peopleCount; i++)
    {
        delete people[i];       // virtual destructor -> correct cleanup
        people[i] = nullptr;
    }
    peopleCount = 0;
}

void GameEngine::setLeaderBoard(LeaderBoard* board) { leaderBoard = board; }
GameState GameEngine::getState() const { return state; }
void GameEngine::setState(GameState s) { state = s; }

// ----------------------- File loading -----------------------

void GameEngine::loadRules()
{
    // defaults
    maxTurns = 25;
    startCredibility = 100;
    wrongTurnPenalty = 5;
    wrongWordPenalty = 10;

    try
    {
        ifstream in("rules.txt");
        if (!in)
            throw FileException("rules.txt not found.");

        string line, parts[2];
        int found = 0;
        while (getline(in, line))
        {
            line = trim(line);
            if (line.empty())
                continue;
            if (splitLine(line, '=', parts, 2) != 2)
                throw FileException("rules.txt is corrupted.");
            if (parts[0] == "Max_Turns")
                { maxTurns = atoi(parts[1].c_str()); found++; }
            else if (parts[0] == "Starting_Credibility")
                { startCredibility = atoi(parts[1].c_str()); found++; }
            else if (parts[0] == "Every_Wrong_Turn")
                { wrongTurnPenalty = abs(atoi(parts[1].c_str())); found++; }
            else if (parts[0] == "Every_Wrong_Word")
                { wrongWordPenalty = abs(atoi(parts[1].c_str())); found++; }
        }
        if (found < 4 || maxTurns <= 0 || startCredibility <= 0)
            throw FileException("rules.txt is corrupted.");
    }
    catch (FileException& e)
    {
        cout << e.what() << " Using default rules.\n";
        maxTurns = 25;
        startCredibility = 100;
        wrongTurnPenalty = 5;
        wrongWordPenalty = 10;
    }
}

// Picks a random culprit profile from clue.txt and loads both words
void GameEngine::loadClues()
{
    ifstream in("clue.txt");
    if (!in)
        throw FileException("clue.txt not found.");

    string roles[7], word1[7], word2[7];
    string line, parts[3];
    int count = 0;
    getline(in, line); // header
    while (getline(in, line) && count < 7)
    {
        line = trim(line);
        if (line.empty())
            continue;
        if (splitLine(line, '|', parts, 3) != 3)
            throw FileException("clue.txt is corrupted.");
        roles[count] = parts[0];
        word1[count] = parts[1];
        word2[count] = parts[2];
        count++;
    }
    if (count != 7)
        throw FileException("clue.txt must have 7 profiles.");

    profileIndex = rand() % 7;
    culpritRole = roles[profileIndex];
    scrabble.loadWords(word1[profileIndex], word2[profileIndex]);
}

// Factory: creates the correct derived object for a role
Character* GameEngine::createCharacter(const string& name, const string& role,
                                       const string& nat, char letter, int pos)
{
    if (role == "Victim")    return new Victim(name, nat, letter, pos);
    if (role == "Cook")      return new Cook(name, nat, letter, pos);
    if (role == "Guard")     return new Guard(name, nat, letter, pos);
    if (role == "Servant")   return new Servant(name, nat, letter, pos);
    if (role == "Child")     return new Child(name, nat, letter, pos);
    if (role == "Partner 1" || role == "Partner 2")
        return new Partner(name, role, nat, letter, pos);
    if (role == "PA")        return new PA(name, nat, letter, pos);
    throw FileException("Unknown role '" + role + "' in characters.txt.");
}

// Reads all 8 people; letter is taken from the selected profile column
void GameEngine::loadCharacters()
{
    ifstream in("characters.txt");
    if (!in)
        throw FileException("characters.txt not found.");

    freePeople();
    culpritIndex = -1;

    string line, parts[12];
    getline(in, line); // header
    while (getline(in, line) && peopleCount < 8)
    {
        line = trim(line);
        if (line.empty())
            continue;
        if (splitLine(line, '|', parts, 12) != 12 || parts[profileIndex + 4].empty())
            throw FileException("characters.txt is corrupted.");

        int pos = atoi(parts[3].c_str());
        char letter = (char)toupper(parts[profileIndex + 4][0]);
        Character* c = createCharacter(parts[0], parts[1], parts[2], letter, pos);
        people[peopleCount] = c;

        // isCulprit is always 0 in file, set at runtime on selected culprit
        if (parts[1] == culpritRole)
        {
            c->isCulprit = true;   // allowed: GameEngine is a friend of Character
            culpritIndex = peopleCount;
        }
        peopleCount++;
    }
    if (peopleCount != 8)
        throw FileException("characters.txt must contain 8 people.");
    if (culpritIndex == -1)
        throw FileException("Culprit role from clue.txt not found in characters.txt.");
}

// Reads 7 locations; letter is taken from the selected profile column
void GameEngine::loadLocations()
{
    ifstream in("locations.txt");
    if (!in)
        throw FileException("locations.txt not found.");

    cottage.clear();
    string line, parts[9];
    getline(in, line); // header
    while (getline(in, line) && cottage.getLocationCount() < 7)
    {
        line = trim(line);
        if (line.empty())
            continue;
        if (splitLine(line, '|', parts, 9) != 9 || parts[profileIndex + 2].empty())
            throw FileException("locations.txt is corrupted.");
        int pos = atoi(parts[1].c_str());
        char letter = (char)toupper(parts[profileIndex + 2][0]);
        cottage.addLocation(Location(parts[0], letter, pos));
    }
    if (cottage.getLocationCount() != 7)
        throw FileException("locations.txt must contain 7 locations.");
}

// ----------------------- Display -----------------------

void GameEngine::showTitle() const
{
    cout << "=========================================================\n";
    cout << "                    THE LOCKER HEIST\n";
    cout << "        A Detective Game backed by Principles of OOP\n";
    cout << "=========================================================\n";
}

void GameEngine::showFile(const string& fileName) const
{
    ifstream in(fileName);
    if (!in)
        throw FileException(fileName + " not found.");
    string line;
    bool empty = true;
    while (getline(in, line))
    {
        cout << line << "\n";
        empty = false;
    }
    if (empty)
        throw FileException(fileName + " is empty or corrupted.");
}

void GameEngine::showMainMenu() const
{
    cout << "\n=========================================================\n";
    cout << "               THE LOCKER HEIST -- MAIN MENU\n";
    cout << "=========================================================\n";
    cout << "      [" << NEW_GAME << "] New Game\n";
    cout << "      [" << LEADER_BOARD << "] View Leader/Score Board\n";
    cout << "      [" << ABOUT << "] About\n";
    cout << "      [" << RULES << "] Rules\n";
    cout << "      [" << EXIT_GAME << "] Exit\n";
    cout << "=========================================================\n";
}

void GameEngine::showGameMenu() const
{
    cout << "\n======== Game Menu ========\n";
    cout << "[1] Visit a Location\n";
    cout << "[2] Interview a Person\n";
    cout << "[3] View Scrabble Board (free - no turn)\n";
    cout << "[4] Form a Word\n";
    cout << "[5] Accuse a Suspect\n";
    cout << "[6] Quit\n";
    cout << "\n--- TURN " << (detective.getTurns() + 1) << " of " << maxTurns << " ---\n";
}

void GameEngine::showStatus() const
{
    cout << "\nCredibility: " << detective.getCredibility()
         << " | Turns used: " << detective.getTurns() << "/" << maxTurns << "\n";
    cout << "Rack (Word 1): ";
    rackWord1.display();
    cout << "\nRack (Word 2): ";
    rackWord2.display();
    cout << "\n";
    scrabble.display();
}

// ----------------------- Game flow -----------------------

void GameEngine::startNewGame()
{
    clearScreen();
    cout << "=========================================================\n";
    cout << "               THE LOCKER HEIST -- NEW GAME\n";
    cout << "=========================================================\n";

    // Name: non-empty, no spaces (use _ or . instead)
    string name;
    while (true)
    {
        cout << "Enter detective name (use _ or . for space): ";
        getline(cin, name);
        name = trim(name);
        if (name.empty())
        {
            cout << InvalidInputException("Name cannot be empty.").what() << "\n";
            continue;
        }
        bool hasSpace = false;
        for (size_t i = 0; i < name.length(); i++)
            if (name[i] == ' ' || name[i] == '\t')
                hasSpace = true;
        if (hasSpace)
        {
            cout << InvalidInputException("Name cannot contain spaces. "
                                          "Use _ or . instead.").what() << "\n";
            continue;
        }
        break;
    }

    // Fresh Detective, Cottage and Scrabble
    loadRules();
    detective.reset(name, startCredibility);
    rackWord1.clear();
    rackWord2.clear();
    loadClues();        // random culprit profile + words into Scrabble
    loadCharacters();   // sets isCulprit on the matching character
    loadLocations();
    for (int i = 0; i < 8; i++)
        interviewed[i] = false;

    cout << "\nRules: Max turns = " << maxTurns << ", Starting credibility = "
         << startCredibility << ", Wrong step = -" << wrongTurnPenalty
         << ", Wrong word = -" << wrongWordPenalty << "\n";
    cout << "A culprit has been secretly chosen. The game begins!\n";
    state = PLAYING;
}

void GameEngine::penalty(int amount)
{
    detective.loseCredibility(amount);
    cout << "-" << amount << " credibility. Credibility now: "
         << detective.getCredibility() << "\n";
}

void GameEngine::playTurn(int choice)
{
    if (state != PLAYING)
        return;

    try
    {
        switch (choice)
        {
        case 1:
            detective.useTurn();
            visitLocation();
            break;
        case 2:
            detective.useTurn();
            interviewPerson();
            break;
        case 3:
            scrabble.display();   // free, no turn
            break;
        case 4:
            detective.useTurn();
            formWord();
            break;
        case 5:
            detective.useTurn();
            accuseSuspect();
            break;
        case 6:
            cout << "You left the investigation.\n";
            finishGame(false);
            break;
        default:
            detective.useTurn();
            penalty(wrongTurnPenalty);
            throw InvalidInputException("Choose an option from 1 to 6.");
        }
    }
    catch (GameException&)
    {
        checkEndConditions();
        throw;  // re-thrown so that main() catches and displays it
    }
    checkEndConditions();
}

void GameEngine::checkEndConditions()
{
    if (state != PLAYING)
        return;
    if (detective.getCredibility() <= 0)
    {
        cout << "\nYour credibility has dropped to zero!\n";
        finishGame(false);
    }
    else if (detective.getTurns() >= maxTurns)
    {
        cout << "\nYou have used all " << maxTurns << " turns!\n";
        finishGame(false);
    }
}

// Adds the clue letter to the proper rack and places it on the board
void GameEngine::collectClue(const Clue& clue)
{
    scrabble.placeLetter(clue);
    if (clue.clueRow == WORD_1)
        rackWord1.addLetter(clue.clueLetter);
    else
        rackWord2.addLetter(clue.clueLetter);
    cout << "Letter " << clue.clueLetter << " collected at position "
         << clue.cluePosition << " of Word " << (clue.clueRow + 1) << ".\n";
    cout << "Letter has been placed.\n";
}

void GameEngine::visitLocation()
{
    cottage.displayLocations();
    int pick = readInt("Pick: ");
    if (pick < 1 || pick > cottage.getLocationCount())
    {
        penalty(wrongTurnPenalty);
        throw InvalidPositionException("Location number must be between 1 and "
                                       + to_string(cottage.getLocationCount()) + ".");
    }
    int index = pick - 1;
    const Location& loc = cottage.getLocation(index);

    if (cottage.isSearched(index))
    {
        cout << "\nYou have already searched the " << loc.locName << ".\n";
        if (readYesNo("Search again? (Y/N): ") == 'Y')
            cout << "Letter " << loc.letterClueLoc << " is at position "
                 << loc.boardPosLoc << " of Word 1.\n";
        return;
    }

    cout << "\nYou have NOT searched the " << loc.locName << " yet.\n";
    if (readYesNo("Search? (Y/N): ") == 'N')
        return;
    Clue clue = cottage.searchLocation(index);
    collectClue(clue);
}

void GameEngine::interviewPerson()
{
    cout << "\n====== Character Menu ======\n";
    for (int i = 0; i < peopleCount; i++)
    {
        cout << "[" << (i + 1) << "] " << *people[i] << " -- "
             << (interviewed[i] ? "Interviewed" : "NOT Interviewed") << "\n";
    }
    cout << "============================\n";

    int pick = readInt("Pick: ");
    if (pick < 1 || pick > peopleCount)
    {
        penalty(wrongTurnPenalty);
        throw InvalidInputException("Person number must be between 1 and "
                                    + to_string(peopleCount) + ".");
    }
    int index = pick - 1;
    Character* person = people[index];

    // Polymorphism: each class reports its own credibility condition
    if (detective.getCredibility() < person->requiredCredibility())
    {
        penalty(wrongTurnPenalty);
        throw AccessDeniedException(person->getName() + " can be interviewed only if credibility >= "
                                    + to_string(person->requiredCredibility()) + ".");
    }

    if (interviewed[index])
    {
        cout << "\nYou have already interviewed " << person->getName() << ".\n";
        if (readYesNo("Interview again? (Y/N): ") == 'Y')
        {
            Clue c = person->getClue();
            cout << "Letter " << c.clueLetter << " is at position "
                 << c.cluePosition << " of Word 2.\n";
        }
        return;
    }

    cout << "\nYou have NOT interviewed " << person->getName() << " yet.\n";
    if (readYesNo("Interview? (Y/N): ") == 'N')
        return;
    person->display();      // runtime polymorphism
    cout << "\n";
    collectClue(person->getClue());
    interviewed[index] = true;
}

void GameEngine::formWord()
{
    cout << "\n";
    scrabble.display();
    int row = readInt("Which word do you want to form? (1/2): ");
    if (row != 1 && row != 2)
    {
        penalty(wrongTurnPenalty);
        throw InvalidInputException("Word number must be 1 or 2.");
    }
    WordRow wr = (row == 1) ? WORD_1 : WORD_2;
    if (scrabble.isSolved(wr))
        throw InvalidWordException("Word " + to_string(row) + " is already solved.");
    if (!scrabble.isRowComplete(wr))
        throw InvalidWordException("Word " + to_string(row)
                                   + " is not complete yet. Collect all its letters first.");

    cout << "Letters on board: " << scrabble.getRowLetters(wr) << "\n";
    cout << "Type the word: ";
    string guess;
    getline(cin, guess);

    if (!scrabble.checkWord(wr, guess))
    {
        penalty(wrongWordPenalty);
        throw InvalidWordException("'" + toUpper(trim(guess)) + "' is not the correct word.");
    }

    detective.addSolvedWord();
    cout << "Correct! Word " << row << " is " << scrabble.getTargetWord(wr) << ".\n";

    if (scrabble.bothSolved())
    {
        Character* culprit = people[culpritIndex];
        TileRack clue = rackWord1 + rackWord2;   // Module 11: operator+
        cout << "\nBoth words solved:\n  ";
        clue.display();
        cout << "\n  " << scrabble.getTargetWord(WORD_1) << " + "
             << scrabble.getTargetWord(WORD_2) << " = " << culprit->getNationality()
             << " -> " << culpritRole << " is Culprit!\n";
        cout << "  Culprit role from clue.txt: " << culpritRole
             << " (" << culprit->getName() << ")\n";
    }
}

void GameEngine::accuseSuspect()
{
    cout << "\n====== Accuse a Suspect ======\n";
    int number = 0;
    int map[8];
    for (int i = 0; i < peopleCount; i++)
    {
        if (people[i]->getRole() == "Victim")
            continue;   // the victim is not a suspect
        map[number] = i;
        number++;
        cout << "[" << number << "] " << *people[i] << "\n";
    }
    cout << "==============================\n";

    int pick = readInt("Accuse: ");
    if (pick < 1 || pick > number)
    {
        penalty(wrongTurnPenalty);
        throw InvalidInputException("Suspect number must be between 1 and "
                                    + to_string(number) + ".");
    }
    Character* accused = people[map[pick - 1]];
    cout << "Accuse: " << *accused << "\n";

    if (accused->getIsCulprit())
    {
        cout << accused->getName() << " is the culprit!\n";
        finishGame(true);
    }
    else
    {
        cout << accused->getName() << " is NOT the culprit!\n";
        finishGame(false);
    }
}

void GameEngine::finishGame(bool won)
{
    state = won ? WON : LOST;
    Character* culprit = (culpritIndex >= 0) ? people[culpritIndex] : nullptr;
    string culpritText = culprit ? (culpritRole + " " + culprit->getName()) : culpritRole;
    int turnsLeft = maxTurns - detective.getTurns();
    if (turnsLeft < 0)
        turnsLeft = 0;

    cout << "\n=========================================================\n";
    cout << "    " << detective.getName() << (won ? " WIN!" : " LOSE!") << "\n";
    cout << "    Final credibility: " << detective.getCredibility()
         << "  ||  Turns used: " << detective.getTurns()
         << "  ||  Culprit: " << culpritText << "\n";
    cout << "=========================================================\n";

    if (leaderBoard != nullptr)
    {
        try
        {
            leaderBoard->addScore(detective.getName(), won,
                                  detective.getCredibility(), turnsLeft, culpritRole);
        }
        catch (GameException& e)
        {
            cout << e.what() << "\n";
        }
    }
}
