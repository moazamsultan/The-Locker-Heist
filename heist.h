// =====================================================================
//  THE LOCKER HEIST - A Detective Game backed by Principles of OOP
//  File: heist.h  (Interface / Declarations)
//  CL1004 - Object Oriented Programming, Fall 2026
// =====================================================================
#ifndef HEIST_H
#define HEIST_H

#include <iostream>
#include <string>
using namespace std;

// =====================================================================
//  MODULE 1: ENUMERATIONS
//  Enums give readable names to fixed sets of integer constants, so the
//  code says "WORD_1" instead of a magic number like 0.
// =====================================================================

// State of the player / game session
enum GameState { MENU, PLAYING, WON, LOST, EXIT };

// Options of the Main Menu (starts from 1 to match the printed menu)
enum MenuChoice { NEW_GAME = 1, LEADER_BOARD, ABOUT, RULES, EXIT_GAME };

// Which row of the Scrabble board a letter belongs to
enum WordRow { WORD_1, WORD_2 };

// =====================================================================
//  MODULE 1: STRUCTURES
//  Structs group related plain data together. They improve code
//  reusability because the same small bundle of data is passed between
//  many classes (e.g. Clue moves data from Location/Character to Scrabble).
// =====================================================================

// One cell of the Scrabble board or one tile inside a rack
struct Tile
{
    char tileLetter;
    bool filled;

    Tile();
    Tile(char letter, bool isFilled);

    // Module 11: equality operator to compare letters
    bool operator==(const Tile& other) const;
    bool operator!=(const Tile& other) const;

    friend ostream& operator<<(ostream& out, const Tile& tile);
    friend istream& operator>>(istream& in, Tile& tile);
};

// A clue is a carrier: letter + its position + its row
struct Clue
{
    char clueLetter;
    int cluePosition;   // 1-based board position
    WordRow clueRow;

    Clue();
    Clue(char letter, int position, WordRow row);
};

// One location of the cottage (gives a letter for Word 1)
struct Location
{
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;

    Location();
    Location(const string& name, char letter, int position);

    Clue getClue() const;

    friend ostream& operator<<(ostream& out, const Location& loc);
    friend istream& operator>>(istream& in, Location& loc);
};

// =====================================================================
//  MODULE 7: EXCEPTION HANDLING
//  GameException is the base of every exception thrown by the game.
//  Derived classes describe specific problems. They are thrown by
//  Scrabble, TileRack, Cottage and GameEngine and are caught in main().
// =====================================================================
class GameException
{
protected:
    string message;
public:
    GameException(const string& msg = "Unknown game error.");
    virtual ~GameException();
    virtual string what() const;
};

class InvalidInputException : public GameException
{
public:
    InvalidInputException(const string& msg = "Invalid input.");
    string what() const override;
};

class InvalidPositionException : public GameException
{
public:
    InvalidPositionException(const string& msg = "Invalid board position.");
    string what() const override;
};

class SlotFilledException : public GameException
{
public:
    SlotFilledException(const string& msg = "This slot is already filled.");
    string what() const override;
};

class RackFullException : public GameException
{
public:
    RackFullException(const string& msg = "Tile rack is full.");
    string what() const override;
};

class RackEmptyException : public GameException
{
public:
    RackEmptyException(const string& msg = "Tile rack is empty.");
    string what() const override;
};

class InvalidWordException : public GameException
{
public:
    InvalidWordException(const string& msg = "Invalid word.");
    string what() const override;
};

class AccessDeniedException : public GameException
{
public:
    AccessDeniedException(const string& msg = "Not enough credibility.");
    string what() const override;
};

class FileException : public GameException
{
public:
    FileException(const string& msg = "File not found or corrupted.");
    string what() const override;
};

// =====================================================================
//  MODULE 8: TEMPLATES - DynamicArray<T>
//  A generic, deep-copying dynamic array. Used by Cottage (Location),
//  Scrabble (Tile) and TileRack (Tile). Defined in the header because
//  templates must be visible where they are instantiated.
// =====================================================================
template <typename T>
class DynamicArray
{
private:
    T* data;
    int size;       // number of used elements
    int capacity;   // number of allocated elements

public:
    DynamicArray(int cap = 0)
    {
        capacity = (cap > 0) ? cap : 0;
        size = 0;
        data = (capacity > 0) ? new T[capacity] : nullptr;
    }

    // Deep copy constructor
    DynamicArray(const DynamicArray<T>& other)
    {
        capacity = other.capacity;
        size = other.size;
        data = (capacity > 0) ? new T[capacity] : nullptr;
        for (int i = 0; i < size; i++)
            data[i] = other.data[i];
    }

    // Deep copy assignment operator
    DynamicArray<T>& operator=(const DynamicArray<T>& other)
    {
        if (this != &other)
        {
            delete[] data;
            capacity = other.capacity;
            size = other.size;
            data = (capacity > 0) ? new T[capacity] : nullptr;
            for (int i = 0; i < size; i++)
                data[i] = other.data[i];
        }
        return *this;
    }

    ~DynamicArray()
    {
        delete[] data;
        data = nullptr;
    }

    // Grows the array (doubles capacity) when it is full
    void push(const T& item)
    {
        if (size == capacity)
        {
            int newCap = (capacity == 0) ? 1 : capacity * 2;
            T* temp = new T[newCap];
            for (int i = 0; i < size; i++)
                temp[i] = data[i];
            delete[] data;
            data = temp;
            capacity = newCap;
        }
        data[size++] = item;
    }

    // Removes the last element
    void pop()
    {
        if (size == 0)
            throw GameException("DynamicArray is empty.");
        size--;
    }

    // Fills the whole capacity with one value (used for fixed boards)
    void fill(const T& item)
    {
        for (int i = 0; i < capacity; i++)
            data[i] = item;
        size = capacity;
    }

    T& operator[](int index)
    {
        if (index < 0 || index >= size)
            throw InvalidPositionException("Array index out of range.");
        return data[index];
    }

    const T& operator[](int index) const
    {
        if (index < 0 || index >= size)
            throw InvalidPositionException("Array index out of range.");
        return data[index];
    }

    int getSize() const { return size; }
    int getCapacity() const { return capacity; }
    void clear() { size = 0; }
};

// =====================================================================
//  MODULE 5: TileRack
//  Holds the letters collected by the detective (one rack per word).
//  Aggregation: TileRack <>-- Tile
// =====================================================================
class TileRack
{
private:
    // --- Earlier raw DMA logic (kept as required by Module 8) ---
    // Tile* tiles;
    // int count;
    // int maxTiles;
    DynamicArray<Tile> tiles;
    int maxTiles;

public:
    TileRack(int maxSize = 8);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    void addTile(const Tile& tile);
    void addLetter(char letter);
    char removeLetter();
    int getCount() const;
    int getMaxTiles() const;
    bool isFull() const;
    bool isEmpty() const;
    bool hasLetter(char letter) const;
    void display() const;
    void clear();

    // Module 11: merge both racks with a space between them
    TileRack operator+(const TileRack& other) const;
};

// =====================================================================
//  MODULE 4: Scrabble (jagged board)
//  Row 1 has 7 slots (Word 1 from locations), Row 2 has 8 slots
//  (Word 2 from characters). Position of a tile = its index in the row.
// =====================================================================
class Scrabble
{
private:
    static const int ROWS = 2;
    static const int WORD1_LEN = 7;
    static const int WORD2_LEN = 8;

    // --- Earlier raw jagged DMA logic (kept as required by Module 8) ---
    // Tile** board;            // board[0] -> 7 tiles, board[1] -> 8 tiles
    // board = new Tile*[ROWS];
    // board[0] = new Tile[WORD1_LEN];
    // board[1] = new Tile[WORD2_LEN];
    DynamicArray<Tile>* board;  // jagged: array of 2 rows with different sizes

    string targetWords[ROWS];
    bool solved[ROWS];

    int rowLength(WordRow row) const;

public:
    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void loadWords(const string& word1, const string& word2);
    void reset();
    void placeLetter(const Clue& clue);
    bool isRowComplete(WordRow row) const;
    string getRowLetters(WordRow row) const;
    bool checkWord(WordRow row, const string& guess);
    bool isSolved(WordRow row) const;
    bool bothSolved() const;
    string getTargetWord(WordRow row) const;
    void displayRow(WordRow row) const;
    void display() const;

    friend ostream& operator<<(ostream& out, const Scrabble& sc);
    friend istream& operator>>(istream& in, Scrabble& sc);
};

// =====================================================================
//  MODULE 4: Cottage
//  Represents the 7 locations of the cottage.
//  Aggregation: Cottage <>-- Location (array of locations)
// =====================================================================
class Cottage
{
private:
    static const int LOCATION_COUNT = 7;
    // --- Earlier raw DMA logic (kept as required by Module 8) ---
    // Location* locations;
    // locations = new Location[LOCATION_COUNT];
    DynamicArray<Location> locations;

public:
    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    void addLocation(const Location& loc);
    void clear();
    int getLocationCount() const;
    bool isSearched(int index) const;
    Clue searchLocation(int index);
    const Location& getLocation(int index) const;
    void displayLocations() const;
};

// =====================================================================
//  MODULE 3 + 9: CHARACTER HIERARCHY
//
//  Character (abstract)
//   |-- Victim (Business Owner)
//   |-- Detective (Player)
//   |-- Suspect (abstract)
//        |-- BusinessRelations (virtual)  -- Partner, PA
//        |-- HouseHelp                     -- Cook, Guard, Servant
//        |-- CloseRelations (virtual)      -- Child, PA
//  PA inherits from BusinessRelations & CloseRelations -> diamond,
//  solved with virtual inheritance from Suspect.
// =====================================================================
class GameEngine; // forward declaration for friend class

class Character
{
protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;

public:
    Character(const string& name = "", const string& role = "",
              const string& nat = "");
    virtual ~Character();

    // Module 9: pure virtual -> Character is abstract
    virtual void display() const = 0;

    // Interview support (overridden by Victim / Suspect)
    virtual int requiredCredibility() const;
    virtual Clue getClue() const;

    string getName() const;
    string getRole() const;
    string getNationality() const;
    bool getIsCulprit() const;
    void setName(const string& name);

    // Module 11: GameEngine is a friend class of Character
    friend class GameEngine;
    friend ostream& operator<<(ostream& out, const Character& ch);
    friend istream& operator>>(istream& in, Character& ch);
};

// Detective - the player
class Detective : public Character
{
private:
    int credibility;
    int turns;          // turn count only; GameEngine increments it
    int solvedWords;

public:
    Detective(const string& name = "Detective", int startCred = 100);
    ~Detective();

    void display() const override;
    int getCredibility() const;
    int getTurns() const;
    int getSolvedWords() const;
    void loseCredibility(int amount);
    void useTurn();
    void addSolvedWord();
    void reset(const string& name, int startCred);
};

// Victim - Business Owner, interrogated but not a suspect
class Victim : public Character
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Victim(const string& name, const string& nat, char letter, int pos);
    ~Victim();

    void display() const override;
    int requiredCredibility() const override;
    Clue getClue() const override;
};

// Suspect - abstract base of all seven suspects
class Suspect : public Character
{
protected:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Suspect(const string& name, const string& role, const string& nat,
            char letter, int pos);
    virtual ~Suspect();

    void display() const override = 0;
    int requiredCredibility() const override = 0;
    virtual string getCategory() const = 0;
    Clue getClue() const override;
};

class BusinessRelations : virtual public Suspect
{
public:
    BusinessRelations(const string& name, const string& role,
                      const string& nat, char letter, int pos);
    virtual ~BusinessRelations();
    string getCategory() const override;
};

class HouseHelp : public Suspect
{
public:
    HouseHelp(const string& name, const string& role, const string& nat,
              char letter, int pos);
    virtual ~HouseHelp();
    string getCategory() const override;
    int requiredCredibility() const override; // any time -> 0
};

class CloseRelations : virtual public Suspect
{
public:
    CloseRelations(const string& name, const string& role,
                   const string& nat, char letter, int pos);
    virtual ~CloseRelations();
    string getCategory() const override;
};

class Partner : public BusinessRelations
{
public:
    Partner(const string& name, const string& role, const string& nat,
            char letter, int pos);
    ~Partner();
    void display() const override;
    int requiredCredibility() const override;
};

class Cook : public HouseHelp
{
public:
    Cook(const string& name, const string& nat, char letter, int pos);
    ~Cook();
    void display() const override;
};

class Guard : public HouseHelp
{
public:
    Guard(const string& name, const string& nat, char letter, int pos);
    ~Guard();
    void display() const override;
};

class Servant : public HouseHelp
{
public:
    Servant(const string& name, const string& nat, char letter, int pos);
    ~Servant();
    void display() const override;
};

class Child : public CloseRelations
{
public:
    Child(const string& name, const string& nat, char letter, int pos);
    ~Child();
    void display() const override;
    int requiredCredibility() const override;
};

// PA: diamond (BusinessRelations + CloseRelations -> virtual Suspect)
class PA : public BusinessRelations, public CloseRelations
{
public:
    PA(const string& name, const string& nat, char letter, int pos);
    ~PA();
    void display() const override;
    int requiredCredibility() const override;
    string getCategory() const override;
};

// =====================================================================
//  MODULE 6: LeaderBoard (leader/score board)
// =====================================================================
class LeaderBoard
{
private:
    string fileName;
public:
    LeaderBoard(const string& file = "scoreBoard.txt");
    void addScore(const string& detective, bool won, int credibility,
                  int turnsLeft, const string& culprit);
    void display() const;
};

// =====================================================================
//  MODULE 12: GameEngine (Singleton)
//  Composition: GameEngine *-- Detective, Cottage, Scrabble, TileRack
//  Association: GameEngine --> LeaderBoard
//  Dependency : GameEngine ..> GameException
// =====================================================================
class GameEngine
{
private:
    static GameEngine* instance;

    // Composition (owned objects, live and die with GameEngine)
    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    TileRack rackWord1;
    TileRack rackWord2;

    // Association (used, not owned)
    LeaderBoard* leaderBoard;

    // Characters: victim + 7 suspects (owned via pointers)
    Character* people[8];
    int peopleCount;
    bool interviewed[8];
    int culpritIndex;       // index inside people[]
    int profileIndex;       // 0..6 column in locations/characters files
    string culpritRole;

    GameState state;

    // Rules (loaded from rules.txt, with defaults)
    int maxTurns;
    int startCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;

    GameEngine();                                   // private ctor
    GameEngine(const GameEngine&) = delete;
    GameEngine& operator=(const GameEngine&) = delete;

    void loadRules();
    void loadCharacters();
    void loadLocations();
    void loadClues();
    void freePeople();
    Character* createCharacter(const string& name, const string& role,
                               const string& nat, char letter, int pos);
    void collectClue(const Clue& clue);
    void checkEndConditions();
    void finishGame(bool won);
    void penalty(int amount);

public:
    static GameEngine* getInstance();
    static void destroyInstance();
    ~GameEngine();

    void setLeaderBoard(LeaderBoard* board);
    GameState getState() const;
    void setState(GameState s);

    void showTitle() const;
    void showFile(const string& fileName) const;
    void showMainMenu() const;
    void showGameMenu() const;
    void showStatus() const;

    void startNewGame();
    void playTurn(int choice);

    void visitLocation();
    void interviewPerson();
    void formWord();
    void accuseSuspect();
};

// Helper functions
int readInt(const string& prompt);
char readYesNo(const string& prompt);
int splitLine(const string& line, char delim, string parts[], int maxParts);
string toUpper(const string& s);
string trim(const string& s);
void clearScreen();

#endif
