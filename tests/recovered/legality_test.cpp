#include "test_helpers.h"

int main(){
    setup();
    check(generateLegalMoves(true).size()==20, "starting legal move count");
    Snapshot start;
    check(!makeMove(parseMove("e2e5")) && !makeMove(parseMove("a1a3")) &&
          !makeMove(parseMove("e2e2")), "reject illegal movement");
    check(start.unchanged(), "invalid moves leave state unchanged");

    fen("k3r3/8/8/8/8/8/4R3/4K3 w - - 0 1");
    check(!isInCheck(true), "pinned rook shields king");
    check(containsMove(generatePseudoLegalMoves(true),"e2d2") &&
          !containsMove(generateLegalMoves(true),"e2d2"), "pin filtered");
    Snapshot pinned;
    check(!makeMove(parseMove("e2d2")) && pinned.unchanged(), "reject self check");
    fen("k3r3/8/8/8/8/8/8/4K3 w - - 0 1");
    check(isInCheck(true) && isSquareAttacked(sqrToIndex("e1"),false), "rook check detected");
    check(!containsMove(generateLegalMoves(true),"e1e2"), "can't move along attack");
    for(const Move& move : generateLegalMoves(true)){
        UndoState state=applyMove(move);
        bool safe=!isInCheck(true);
        undoMove(move,state);
        check(safe, "legal check evasion "+moveToString(move));
    }
    fen("4k3/8/8/8/3p4/8/4P3/4K3 w - - 0 1");
    check(isSquareAttacked(sqrToIndex("e3"),false), "black pawn attacks e3");
    check(isSquareAttacked(sqrToIndex("d3"),true), "white pawn attacks d3");
}
