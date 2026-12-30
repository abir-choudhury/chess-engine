#include "test_helpers.h"
#include "evaluation.h"

int main(){
    setup();
    check(evaluateMaterial()==0 && evaluatePosition()==0 && evaluate()==0,"initial symmetry");
    board.fill(EMPTY);
    board[sqrToIndex("a1")]=WHITE_KNIGHT;
    check(evaluate()==270,"knight on a1 = 270");
    board[sqrToIndex("a1")]=EMPTY;
    board[sqrToIndex("d4")]=WHITE_KNIGHT;
    check(evaluate()==340,"knight on d4 = 340");
    board.fill(EMPTY);
    board[sqrToIndex("d5")]=BLACK_KNIGHT;
    check(evaluate()==-340,"black mirrored knight = -340");
}
