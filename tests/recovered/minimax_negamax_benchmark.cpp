// Reconstructed first search benchmark. Timing values are machine-dependent.
#include "test_helpers.h"
#include "search.h"
#include <chrono>
#include <iomanip>

using namespace std;
using namespace chrono;

int main(){
    setup();
    cout<<fixed<<setprecision(4);
    Snapshot startState;
    for(int depth=1;depth<=4;++depth){
        auto start=steady_clock::now();
        int mm=minimax(depth);
        auto mid=steady_clock::now();
        int nm=negamax(depth);
        auto end=steady_clock::now();
        cout<<"\nDepth: "<<depth<<'\n'
            <<"Minimax: "<<mm<<"\nNegamax: "<<nm<<'\n'
            <<"Minimax time: "<<duration<double,milli>(mid-start).count()<<" ms\n"
            <<"Negamax time: "<<duration<double,milli>(end-mid).count()<<" ms\n"
            <<"Best move: "<<moveToString(findBestMoveNegamax(depth))<<'\n';
        check(mm==nm,"algorithm agreement");
        check(startState.unchanged(),"root state restored");
    }
    printBoard();
}
