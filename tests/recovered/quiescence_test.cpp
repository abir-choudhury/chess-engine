// The four original QSearch experiments, with explicit assertions and restoration.
#include "test_helpers.h"
#include "search.h"
#include <chrono>

using namespace std;
using namespace chrono;
constexpr int INF=1000000;

void testPosition(string name,string position,int depth,string expectedNM,string expectedAB,bool poison=false){
    cout<<"\n===== "<<name<<" =====\n";
    fen(position);
    printBoard();
    Snapshot root;
    auto start=steady_clock::now();
    Move nm=findBestMoveNegamax(depth);
    auto mid=steady_clock::now();
    check(root.unchanged(),"Negamax root state");
    Move ab=findBestMoveAlphaBeta(depth);
    auto end=steady_clock::now();
    check(root.unchanged(),"alpha-beta root state");
    cout<<"Without quiescence: "<<moveToString(nm)<<'\n'
        <<"With quiescence:    "<<moveToString(ab)<<'\n'
        <<"Negamax score: "<<negamax(depth)<<'\n'
        <<"Alpha-beta score: "<<alphaBeta(depth,-INF,INF)<<'\n'
        <<"Negamax time: "<<duration<double,milli>(mid-start).count()<<" ms\n"
        <<"Alpha-beta time: "<<duration<double,milli>(end-mid).count()<<" ms\n";
    if(!expectedNM.empty()) check(moveToString(nm)==expectedNM,"Negamax expected move");
    if(!expectedAB.empty()) check(moveToString(ab)==expectedAB,"QSearch expected move");
    if(poison) check(moveToString(ab)!="d1d5","QSearch avoids poisoned rook");
    auto legal=generateLegalMoves(whiteToMove);
    check(containsMove(legal,moveToString(nm)) && containsMove(legal,moveToString(ab)),"both moves legal");
    check(root.unchanged(),"position unchanged after searches");
}

int main(){
    setup();
    testPosition("Free queen","4k3/8/8/3q4/8/8/8/3RK3 w - - 0 1",1,"d1d5","d1d5");
    testPosition("Poisoned rook","4k3/8/2p5/3r4/8/8/8/3QK3 w - - 0 1",1,"d1d5","",true);
    testPosition("Mate in one","7k/8/5KQ1/8/8/8/8/8 w - - 0 1",1,"g6g7","g6g7");
    testPosition("Starting position","rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1",4,"","");
}
