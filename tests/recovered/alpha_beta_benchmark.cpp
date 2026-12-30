// Recovered alpha-beta and MVV-LVA benchmark, adapted for the current QSearch.
// On the pre-QSearch branch, add --pre-qsearch to require exact score agreement.
// --deep includes depths 5 and 6 (may be slow).
#include "test_helpers.h"
#include "search.h"
#include <chrono>
#include <iomanip>
#include <string>

using namespace std;
using namespace chrono;
constexpr int INF=1000000;

int main(int argc,char** argv){
    bool preQSearch=false, deep=false;
    for(int i=1;i<argc;++i){
        string arg=argv[i];
        if(arg=="--pre-qsearch") preQSearch=true;
        else if(arg=="--deep") deep=true;
        else {cerr<<"Unknown option: "<<arg<<'\n';return 1;}
    }
    setup();
    Snapshot root;
    cout<<fixed<<setprecision(4);
    for(int depth=1;depth<=4;++depth){
        auto start=steady_clock::now();
        int mm=minimax(depth);
        auto mid1=steady_clock::now();
        int nm=negamax(depth);
        auto mid2=steady_clock::now();
        int ab=alphaBeta(depth,-INF,INF);
        auto end=steady_clock::now();
        double mmTime=duration<double,milli>(mid1-start).count();
        double nmTime=duration<double,milli>(mid2-mid1).count();
        double abTime=duration<double,milli>(end-mid2).count();
        cout<<"\n===== DEPTH "<<depth<<" =====\n"
            <<"Minimax: "<<mm<<"\nNegamax: "<<nm<<"\nAlpha-beta: "<<ab<<"\n\n"
            <<"Minimax time: "<<mmTime<<" ms\n"
            <<"Negamax time: "<<nmTime<<" ms\n"
            <<"Alpha-beta time: "<<abTime<<" ms\n";
        if(abTime>0) cout<<"Speedup: "<<nmTime/abTime<<"x\n";
        check(mm==nm,"Minimax and Negamax agree");
        if(preQSearch) check(mm==ab,"Pre-QSearch alpha-beta agreement");
        else cout<<"Alpha-beta comparison is informational (QSearch changes leaf scores).\n";
        Move best=findBestMoveAlphaBeta(depth);
        cout<<"Best move: "<<moveToString(best)<<'\n';
        check(containsMove(generateLegalMoves(whiteToMove),moveToString(best)),"best move is legal");
        check(root.unchanged(),"root state restored");
    }
    if(deep){
        cout<<"\n===== ALPHA-BETA DEEP SEARCH =====\n";
        for(int depth=5;depth<=6;++depth){
            auto start=steady_clock::now();
            int score=alphaBeta(depth,-INF,INF);
            cout<<"Depth: "<<depth<<"\nScore: "<<score<<"\nTime: "
                <<duration<double>(steady_clock::now()-start).count()<<" seconds\n";
            check(root.unchanged(),"deep search restores board");
        }
    }
    printBoard();
}
