# Chess Engine — modular refactor

This is the source from main(5).cpp split into C++20 translation units. The existing algorithms, signed piece encoding, game state and interactive commands are preserved. Evaluation and search are empty starter modules for the next lessons.

## Where to put these files

1. In your existing local Git repository, check `git status` and make sure the current working version is committed.
2. Create a branch: `git switch -c modular-refactor`.
3. Extract the archive and copy the contents of this folder into the repository root (where the old main.cpp was). Preserve your existing .git directory. Remove the old root main.cpp only after verifying the new src/main.cpp exists; it is now replaced by the modular layout. Keep a backup of any additional local settings before replacing them.
4. Open the repository root in VS Code. Do not use the single-active-file Code Runner build for this multi-file project.

## Building on Windows with GCC / MinGW-w64

All commands below are run in the repository root. No CMake installation is required for this build.

```powershell
g++ -std=c++20 -O2 -Wall -Wextra -Wshadow -pedantic -Iinclude src/main.cpp src/board.cpp src/movegen.cpp src/move.cpp src/zobrist.cpp src/game.cpp src/perft.cpp src/evaluation.cpp src/search.cpp -o chess_engine.exe
.\chess_engine.exe
```

VS Code: F5 builds and debugs with GDB (if gdb.exe is on PATH); Ctrl+Shift+B builds the debug version. To benchmark, choose Terminal > Run Task > Build chess (release), then run the executable in the terminal. If GDB is installed elsewhere, update miDebuggerPath in .vscode/launch.json.

## Optional CMake build

With CMake and MinGW Makefiles installed:

```powershell
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
.\build\chess_engine.exe
ctest --test-dir build --output-on-failure
```

CMake and Windows-specific VS Code integration were not run here; the direct g++ build and regression tests were run successfully on Linux.

## Regression tests without CMake

```powershell
g++ -std=c++20 -O2 -Wall -Wextra -Wshadow -pedantic -Iinclude src/board.cpp src/movegen.cpp src/move.cpp src/zobrist.cpp src/game.cpp src/perft.cpp src/evaluation.cpp src/search.cpp tests/regression.cpp -o chess_regression.exe
.\chess_regression.exe
```

The tests check starting-position Perft depths 0–5, five other standard positions at depth 4, restoration of board/counters/castling/en passant/history, invalid FEN handling, threefold/fivefold repetition, fifty/seventy-five-move rules, insufficient material, checkmate priority, stalemate, castling, en passant and underpromotion.

## Modules

| Module | Responsibility |
| --- | --- |
| types.h | Piece and result enums, Move and UndoState |
| board | Shared board and game-state definitions, display, coordinates, FEN |
| movegen | Piece move generation, attack checks, legal moves |
| move | Parse, apply, undo, validate and commit moves |
| zobrist | Hash keys, position history, repetition detection |
| game | Draw rules, game-result detection and display |
| perft | Recursive move tests, divide, timing |
| evaluation | Next lesson: evaluateMaterial and positional evaluation |
| search | Future minimax / negamax / alpha-beta |
| main.cpp | Terminal interface only |

Headers declare functions and shared variables. The `extern` declarations refer to the single definitions inside the corresponding source file. Do not include .cpp files inside each other. Build all the source files together.

## Existing limitations (unchanged)

- Draw claims based on an intended move are not implemented.
- Insufficient material detects common cases, not every possible dead position.
- FEN checks structure and some legality constraints, not full reachability.
- The terminal exits after a final result.
- The core still uses shared global state. Evaluation, search and stronger optimization are not implemented yet.
