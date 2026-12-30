#include "test_helpers.h"

int main(){
    setup();
    fen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    check(board[4]==BLACK_KING && board[60]==WHITE_KING && whiteToMove &&
          getCastlingMask()==15 && enPassantTarget==-1, "start FEN");
    fen("r3k2r/ppp2ppp/8/3pP3/8/8/PPP2PPP/R3K2R w KQkq d6 0 10");
    check(enPassantTarget==sqrToIndex("d6") && fullmoveNumber==10 && halfmoveClock==0,"FEN EP and counters");
    fen("4k3/8/8/8/8/8/8/R3K3 b - - 17 31");
    check(!whiteToMove && getCastlingMask()==0 && halfmoveClock==17 && fullmoveNumber==31,"black FEN counters");
    Snapshot saved;
    for(const std::string invalid : {
        "8/8/8/8/8/8/8/8 w - - 0 1",
        "4k3/8/8/8/8/8/8/4K3 x - - 0 1",
        "4k3/8/8/8/8/8/8/4K2 w - - 0 1",
        "4k3/8/8/8/8/8/8/4K3 w - -"
    }){
        check(!loadFen(invalid),"reject malformed FEN");
        check(saved.unchanged(),"failed FEN load is atomic");
    }
}
