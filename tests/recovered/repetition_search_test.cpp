#include "test_helpers.h"
#include "search.h"

constexpr int INF = 1000000;

int main(){
    setup();

    fen("4k3/8/8/8/8/8/8/R3K3 w - - 0 1");

    // Play a complete repetition cycle.
    play("a1a2");
    play("e8e7");
    play("a2a1");
    play("e7e8");

    // Repeat, but leave Black's final move unplayed.
    play("a1a2");
    play("e8e7");
    play("a2a1");

    Snapshot beforeSearch;

    check(alphaBeta(1, -INF, INF) == 0,
          "Search detects upcoming repetition draw");

    check(beforeSearch.unchanged(),
          "Alpha-beta restores game history");

    check(moveToString(findBestMoveAlphaBeta(1)) == "e7e8",
          "Losing side chooses repetition draw");

    check(beforeSearch.unchanged(),
          "Best move search restores game history");

    play("e7e8");

    check(canClaimThreefoldDraw(),
          "Actual threefold repetition");

    check(alphaBeta(3, -INF, INF) == 0,
          "Repeated position evaluated as draw");

    // Test quiescence repetition through check evasions.
    fen("k3r3/8/8/8/8/8/8/4K3 w - - 0 1");

    // Artificially seed repetition counts for testing.
    for(const Move& move : generateLegalMoves(whiteToMove)){
        UndoState state = applyMove(move);
        positionHistory[computeZobristHash()] = 2;
        undoMove(move, state);
    }

    Snapshot beforeQSearch;

    check(alphaBeta(0, -INF, INF) == 0,
          "Quiescence detects repetition");

    check(beforeQSearch.unchanged(),
          "Quiescence restores position history");

    return 0;
}