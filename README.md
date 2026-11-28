# The Locker Heist
A console detective game backed by OOP principles (CL1004 – OOP, Fall 2026).

## Team Members
| Name | Roll Number |
|------|-------------|
| Moazam Sultan | 25F-0726 |
| Syed Ali Abbas | 25F-3070 |
| Kashan | 24F-0681 |

## Files
- `heist.h` – class, struct, enum and template declarations
- `heist.cpp` – implementation
- `main.cpp` – driver that runs the GameEngine (all exceptions caught here)
- `clue.txt`, `locations.txt`, `characters.txt`, `rules.txt`, `about.txt`, `scoreBoard.txt` – data files

## Build / Run
**Visual Studio:** create an Empty C++ Project, add `heist.h`, `heist.cpp`, `main.cpp`,
put all `.txt` files in the project folder (next to the `.vcxproj`), then press Ctrl+F5.

**g++:** `g++ -std=c++17 main.cpp heist.cpp -o heist` then run `heist` from this folder.

## Known Limitations
- Character data is read from `characters.txt`; it cannot be entered in-game.
- Only one culprit profile set (7 profiles) is supported per data file.
- Screen clearing uses `system("cls")`, which is Windows-only.
- The scoreboard is plain text and not sorted.
