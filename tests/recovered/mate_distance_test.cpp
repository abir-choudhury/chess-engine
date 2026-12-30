#include "test_helpers.h"
#include "search.h"
#include "evaluation.h"

constexpr int INF = 1000000;

int main(){
    setup();

    // Mate in one
    fen("7k/8/5KQ1/8/8/8/8/8 w - - 0 1");

    check(alphaBeta(1, -INF, INF) == 99999,
          "Mate in one score");

    check(moveToString(findBestMoveAlphaBeta(3)) == "g6g7",
          "Prefer immediate checkmate");

    // Checkmate at different distances
    fen("7k/6Q1/5K2/8/8/8/8/8 b - - 0 1");

    check(alphaBeta(0, -INF, INF) == -100000,
          "Root checkmate score");

    check(alphaBeta(0, -INF, INF, 5) == -99995,
          "Mate-distance adjustment");

    // Maximum-ply safeguard
    fresh();

    check(alphaBeta(5, -INF, INF, 128) == evaluate(),
          "Maximum-ply safeguard");

    return 0;
}