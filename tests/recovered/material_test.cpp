#include "test_helpers.h"
#include "evaluation.h"

int main(){
    setup();
    std::cout<<"Initial evaluation: "<<evaluateMaterial()<<'\n';
    check(evaluateMaterial()==0,"balanced material");
    board[sqrToIndex("e2")]=EMPTY;
    std::cout<<"White pawn removed: "<<evaluateMaterial()<<'\n';
    check(evaluateMaterial()==-100,"white loses pawn");
    board[sqrToIndex("d8")]=EMPTY;
    std::cout<<"Black queen removed: "<<evaluateMaterial()<<'\n';
    check(evaluateMaterial()==800,"black loses queen too");
}
