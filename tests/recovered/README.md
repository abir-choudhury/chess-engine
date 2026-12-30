# Chess engine: recovered temporary test mains

This archive reconstructs the test mains used while developing the chess engine, from basic board representation through quiescence search. Earlier short, isolated demos have been grouped by topic and converted into checks. Later benchmarks and the 76-check search regression retain their original scenarios. The original modular-refactor regression is also included, along with additional alpha-beta coverage.

These are standalone executables, **not engine source files**. Every `.cpp` here has its own `main()`. Keep the normal `src/main.cpp` intact.

## Install

Extract the ZIP into the root of the existing project (the directory containing `.git`, `include` and `src`). The ZIP only adds `tests/recovered/`; it doesn't replace your existing tests, headers, build settings or game files.

```text
Chess Engine/
├── include/
├── src/
│   └── main.cpp          # Your normal playable engine
├── tests/
│   ├── regression.cpp    # If retained from modular refactor
│   └── recovered/
│       ├── README.md
│       ├── run_tests.ps1
│       ├── test_helpers.h
│       └── [15 standalone .cpp files]
└── .gitignore
```

## Run tests on Windows (PowerShell + MSYS2 GCC)

From the project root, run all correctness tests (13 executables):

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\recovered\run_tests.ps1
```

Run one test:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\recovered\run_tests.ps1 -Name quiescence_test
```

Run the search benchmark with optional deeper search:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tests\recovered\run_tests.ps1 -Name alpha_beta_benchmark -Deep
```

Use `-IncludeBenchmarks` to run all 15 executables, including both timing benchmarks. Use `-Deep` for the optional alpha-beta depths 5 and 6. The runner builds each file separately against all engine sources except `src/main.cpp`. Outputs are placed in `build/recovered-tests/`, which your existing `.gitignore` ignores.

Manual single-test compilation (from the project root):

```powershell
g++ -std=c++20 -O2 -Iinclude tests/recovered/quiescence_test.cpp src/board.cpp src/move.cpp src/movegen.cpp src/zobrist.cpp src/game.cpp src/perft.cpp src/evaluation.cpp src/search.cpp -o quiescence_test.exe
.\quiescence_test.exe
```

**Never compile all test mains together** or link a test main with the engine's main. This will cause multiple definitions of `main()`.

## Test inventory

| File | Coverage |
| --- | --- |
| board_test.cpp | Starting board, square conversion, invalid input, parsing, turn tracking |
| movegen_test.cpp | Pawn, knight, rook, bishop, queen and king generators; blockers, captures and starting pseudo-legal moves |
| legality_test.cpp | Check, attack detection, pinned pieces, illegal moves, legal check evasions |
| special_moves_test.cpp | All white promotion types, black promotion, castling rights, castling through check, en passant, pinned en passant, apply/undo |
| fen_test.cpp | Valid and invalid FEN, side to move, castling, EP, counters, atomic load |
| draw_test.cpp | Threefold/fivefold, fifty/seventy-five-move draws, insufficient material, mate and stalemate |
| perft_test.cpp | Starting position depths 0–5 and divide; state restoration |
| rules_regression.cpp | Original modular-refactor regression (includes five standard perft positions, depth 4) |
| material_test.cpp | 0, -100, +800 material scores |
| pst_test.cpp | Initial symmetry, knight centralization and black mirroring |
| minimax_negamax_benchmark.cpp | Original depth 1–4 search benchmark |
| search_regression.cpp | Original 76 scenarios/checks for Minimax and Negamax (expected 76/76) |
| alpha_beta_benchmark.cpp | Alpha-beta and capture/promotion move-ordering timing benchmark; optional depths 5/6 |
| alpha_beta_regression.cpp | Additional terminal positions, black tactical choice, state restoration |
| quiescence_test.cpp | Free queen, poisoned rook, mate in one and starting position; automatic checks |

## Important compatibility notes

- Target: your current modular C++20 engine after quiescence search. These tests use the existing public headers; no engine changes or extra test-library dependencies are necessary.
- The early demos are reconstructed from our conversation rather than byte-exact snapshots of discarded temporary files. They have been adapted to the current header layout.
- The fixed evaluation numbers in `material_test` and `pst_test` reflect your current hand-designed values. If you deliberately change the evaluation weights, update expected values.
- The original Minimax and Negamax functions must remain available for search regression/benchmark comparisons. If you later remove them, retire or rewrite those tests.
- Minimax uses White's perspective; Negamax and alpha-beta use the side-to-move perspective. With QSearch, alpha-beta may legitimately disagree with plain Minimax/Negamax. The benchmark prints that comparison informationally. **Only use `-PreQSearch` on a build from before quiescence was integrated.**
- The deeper alpha-beta benchmarks can take several seconds or more. Timing varies with hardware, compiler and future changes. No fixed time is treated as a correctness threshold.
- Mate tests use the current fixed mate score (100000). Adapt expected scores when adding mate-distance scoring.
- The quiescence poisoned-rook test requires avoidance of the bad capture, not an arbitrary exact quiet move. This permits different equally good alternatives.
- Existing search still lacks full search-path repetition handling and a maximum-ply safeguard; these tests do not claim to validate those future features.

## Commit to Git

Keep `src/main.cpp` as your regular playable CLI. If it is still a temporary test main, restore the playable version first. Once the tests compile and pass:

```powershell
git status
git add tests/recovered
git commit -m "Recover chess engine regression tests and benchmarks"
git push
```

If you have unrelated uncommitted engine edits, review and commit them separately. Do not add generated executables.
