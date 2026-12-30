// Additional alpha-beta-specific regression coverage for the current QSearch.
#include "test_helpers.h"
#include "search.h"
#include "game.h"
constexpr int INF=1000000;

void terminal(const std::string& position,int expected){
    fen(position);
    Snapshot root;
    for(int depth=0; depth<=2; ++depth){
        check(alphaBeta(depth,-INF,INF)==expected,"terminal depth "+std::to_string(depth));
    }
    check(root.unchanged(),"terminal search restores board");
}

int main(){
    setup();
    terminal("7k/6Q1/5K2/8/8/8/8/8 b - - 0 1",-100000);
    terminal("8/8/8/8/8/5k2/6q1/7K w - - 0 1",-100000);
    terminal("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1",0);
    terminal("4k3/8/8/8/8/8/8/4K3 w - - 0 1",0);
    terminal("4k3/8/8/8/8/8/8/R3K3 w - - 150 80",0);
    fen("r3k2r/ppp2ppp/8/3pP3/8/8/PPP2PPP/R3K2R w KQkq d6 0 10");
    Snapshot root;
    alphaBeta(3,-INF,INF);
    check(root.unchanged(),"alpha-beta state restoration");
    Move m=findBestMoveAlphaBeta(3);
    check(root.unchanged(),"root best move state restoration");
    check(containsMove(generateLegalMoves(whiteToMove),moveToString(m)),"best move legal");
    fen("3rk3/8/8/8/3Q4/8/8/4K3 b - - 0 1");
    check(moveToString(findBestMoveAlphaBeta(1))=="d8d4","black captures queen");
}
