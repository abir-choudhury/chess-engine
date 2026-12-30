// Reconstructed 76-check Minimax/Negamax regression harness.
#include "test_helpers.h"
#include "search.h"
#include "evaluation.h"

using namespace std;
constexpr int MATE = 100000;
int passed=0, failed=0;

void report(const string& name,bool result){
    cout<<(result?"[PASS] ":"[FAIL] ")<<name<<'\n';
    (result?passed:failed)++;
}

void testBestMove(const string& name,const string& position,int depth,const string& expected){
    if(!loadFen(position)){report(name+" FEN",false);return;}
    Move mm=findBestMove(depth);
    Move nm=findBestMoveNegamax(depth);
    report(name+" - Minimax",moveToString(mm)==expected);
    report(name+" - Negamax",moveToString(nm)==expected);
    cout<<"  Expected: "<<expected<<" | MM: "<<moveToString(mm)<<" | NM: "<<moveToString(nm)<<'\n';
}

void testAgreement(const string& name,const string& position){
    if(!loadFen(position)){report(name+" FEN",false);return;}
    for(int depth=1;depth<=3;++depth){
        int mm=minimax(depth), nm=negamax(depth);
        report(name+" - Depth "+to_string(depth),nm==(whiteToMove?mm:-mm));
        cout<<"  MM: "<<mm<<" | NM: "<<nm<<'\n';
    }
}

void testTerminal(const string& name,const string& position,int expectedMM,int expectedNM){
    if(!loadFen(position)){report(name+" FEN",false);return;}
    for(int depth=0;depth<=2;++depth){
        report(name+" - Minimax depth "+to_string(depth),minimax(depth)==expectedMM);
        report(name+" - Negamax depth "+to_string(depth),negamax(depth)==expectedNM);
    }
}

void testStateRestoration(){
    if(!loadFen("r3k2r/ppp2ppp/8/3pP3/8/8/PPP2PPP/R3K2R w KQkq d6 0 10")){
        report("State restoration FEN",false);return;
    }
    Snapshot original;
    int originalEval=evaluate();
    auto verify=[&](const string& name){
        report(name+" - Board",board==original.squares);
        report(name+" - Side to move",whiteToMove==original.turn);
        report(name+" - Castling rights",getCastlingMask()==original.castle);
        report(name+" - En passant",enPassantTarget==original.ep);
        report(name+" - Move counters",halfmoveClock==original.half && fullmoveNumber==original.full);
        report(name+" - Zobrist hash",computeZobristHash()==original.hash);
        report(name+" - Position history",positionHistory==original.history);
        report(name+" - Evaluation",evaluate()==originalEval);
    };
    minimax(3);verify("Minimax");
    negamax(3);verify("Negamax");
    findBestMove(3);verify("Best move MM");
    findBestMoveNegamax(3);verify("Best move NM");
}

int main(){
    setup();
    cout<<"\n===== CAPTURE TESTS =====\n";
    testBestMove("White captures free queen","4k3/8/8/3q4/8/8/8/3RK3 w - - 0 1",1,"d1d5");
    testBestMove("Black captures free queen","3rk3/8/8/8/3Q4/8/8/4K3 b - - 0 1",1,"d8d4");
    cout<<"\n===== CHECKMATE TESTS =====\n";
    testBestMove("White mate in one","7k/8/5KQ1/8/8/8/8/8 w - - 0 1",1,"g6g7");
    testBestMove("Black mate in one","8/8/8/8/8/5kq1/8/7K b - - 0 1",1,"g3g2");
    cout<<"\n===== TERMINAL POSITIONS =====\n";
    testTerminal("White wins","7k/6Q1/5K2/8/8/8/8/8 b - - 0 1",MATE,-MATE);
    testTerminal("Black wins","8/8/8/8/8/5k2/6q1/7K w - - 0 1",-MATE,-MATE);
    testTerminal("Stalemate","7k/5Q2/6K1/8/8/8/8/8 b - - 0 1",0,0);
    testTerminal("Insufficient material","4k3/8/8/8/8/8/8/4K3 w - - 0 1",0,0);
    testTerminal("75-move draw","4k3/8/8/8/8/8/8/R3K3 w - - 150 80",0,0);
    cout<<"\n===== ALGORITHM AGREEMENT =====\n";
    testAgreement("White to move","4k3/8/8/8/8/8/8/R3K3 w - - 0 1");
    testAgreement("Black to move","4k3/8/8/8/8/8/8/R3K3 b - - 0 1");
    cout<<"\n===== STATE RESTORATION =====\n";
    testStateRestoration();
    cout<<"\nPassed: "<<passed<<"\nFailed: "<<failed<<"\nTotal: "<<passed+failed<<'\n';
    return failed==0 && passed==76 ? 0:1;
}
