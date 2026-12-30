#include "test_helpers.h"

void undoTest(const std::string& notation){
    auto moves=generateLegalMoves(whiteToMove);
    check(containsMove(moves,notation),"generated "+notation);
    Snapshot state;
    Move move=parseMove(notation);
    UndoState undo=applyMove(move);
    undoMove(move,undo);
    check(state.unchanged(),"apply/undo "+notation);
}

int main(){
    setup();
    fen("4k3/P7/8/8/8/8/7p/4K3 w - - 0 1");
    for(char p:std::string("qrbn")){
        undoTest(std::string("a7a8")+p);
    }
    check(!makeMove(parseMove("a7a8")), "reject unspecified promotion");
    play("a7a8n");
    check(board[0]==WHITE_KNIGHT,"white underpromotion");
    play("h2h1q");
    check(board[63]==BLACK_QUEEN,"black queen promotion");

    fen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
    undoTest("e1g1"); undoTest("e1c1");
    play("e1g1");
    check(board[62]==WHITE_KING && board[61]==WHITE_ROOK && !whiteKingSideCastle && !whiteQueenSideCastle,"white castles");
    undoTest("e8c8");
    play("e8c8");
    check(board[2]==BLACK_KING && board[3]==BLACK_ROOK && getCastlingMask()==0,"black castles");
    fen("4kr2/8/8/8/8/8/8/4K2R w K - 0 1");
    check(!containsMove(generateLegalMoves(true),"e1g1"),"cannot castle through check");
    fen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
    play("h1h2");
    check(!whiteKingSideCastle && whiteQueenSideCastle,"rook movement loses right");

    fen("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 10");
    undoTest("e5d6");
    play("e5d6");
    check(board[sqrToIndex("d6")]==WHITE_PAWN && board[sqrToIndex("d5")]==EMPTY && enPassantTarget==-1,"en passant capture");
    fen("k3r3/8/8/3pP3/8/8/8/4K3 w - d6 0 10");
    check(!containsMove(generateLegalMoves(true),"e5d6"),"pinned en passant illegal");
    check(!hasLegalEnPassant(),"unavailable en passant excluded from hash");
}
