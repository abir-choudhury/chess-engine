// Reconstructed from the initial indexing, board display and move parsing tests.
#include "test_helpers.h"

int main(){
    setup();
    printBoard();
    check(sqrToIndex("a8") == 0 && sqrToIndex("h1") == 63, "index orientation");
    check(sqrToIndex("e2") == 52 && sqrToIndex("e4") == 36, "e-file indexing");
    for(int i=0; i<64; ++i){
        if(sqrToIndex(indexToSqr(i)) != i) check(false, "square round trip");
    }
    check(true, "all 64 square round trips");
    check(sqrToIndex("i2") == -1 && sqrToIndex("e9") == -1 &&
          sqrToIndex("a") == -1 && indexToSqr(-1).empty() &&
          indexToSqr(64).empty(), "invalid square validation");
    check(board[0] == BLACK_ROOK && board[4] == BLACK_KING &&
          board[60] == WHITE_KING && board[63] == WHITE_ROOK, "back ranks");
    check(std::count(board.begin(), board.end(), WHITE_PAWN) == 8 &&
          std::count(board.begin(), board.end(), BLACK_PAWN) == 8 &&
          std::count(board.begin(), board.end(), EMPTY) == 32, "starting pawn and empty counts");
    Move move = parseMove("e2e4");
    check(move.from == 52 && move.to == 36, "parse e2e4");
    check(parseMove("e2").from == -1 && parseMove("e9e4").from == -1, "invalid moves");
    play("e2e4");
    check(board[52] == EMPTY && board[36] == WHITE_PAWN && !whiteToMove, "apply and turn");
    check(!makeMove(parseMove("d2d4")), "wrong side rejected");
}
