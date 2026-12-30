#include "board.h"
#include "search.h"
#include "move.h"
#include "movegen.h"
#include "evaluation.h"
#include "zobrist.h"
#include <iostream>
#include <string>

using namespace std;

int passed = 0;
int failed = 0;

void check(string name, bool condition){
    cout << (condition ? "[PASS] " : "[FAIL] ")
         << name << '\n';

    if(condition){
        passed++;
    }
    else{
        failed++;
    }
}

string moveToString(const Move& move){
    if(move.from == -1 || move.to == -1){
        return "none";
    }

    return indexToSqr(move.from) + indexToSqr(move.to);
}

void testBestMove(string name, string fen,
                  int depth, string expected){

    if(!loadFen(fen)){
        check(name + " - FEN loading", false);
        return;
    }

    Move mm = findBestMove(depth);
    Move nm = findBestMoveNegamax(depth);

    check(name + " - Minimax",
          moveToString(mm) == expected);

    check(name + " - Negamax",
          moveToString(nm) == expected);

    cout << "  Expected: " << expected << '\n';
    cout << "  Minimax:  " << moveToString(mm) << '\n';
    cout << "  Negamax:  " << moveToString(nm) << '\n';
}

void testAgreement(string name, string fen){

    if(!loadFen(fen)){
        check(name + " - FEN loading", false);
        return;
    }

    for(int depth = 1; depth <= 3; depth++){

        int mm = minimax(depth);
        int nm = negamax(depth);

        int expected = whiteToMove ? mm : -mm;

        check(name + " - Depth " + to_string(depth),
              nm == expected);

        cout << "  MM: " << mm
             << " | NM: " << nm << '\n';
    }
}

void testTerminal(string name, string fen,
                  int expectedMM, int expectedNM){

    if(!loadFen(fen)){
        check(name + " - FEN loading", false);
        return;
    }

    for(int depth = 0; depth <= 2; depth++){

        check(name + " - Minimax depth " + to_string(depth),
              minimax(depth) == expectedMM);

        check(name + " - Negamax depth " + to_string(depth),
              negamax(depth) == expectedNM);
    }
}

void testStateRestoration(){

    // Includes castling rights and an en-passant target.
    string fen =
        "r3k2r/ppp2ppp/8/3pP3/8/8/PPP2PPP/R3K2R w KQkq d6 0 10";

    if(!loadFen(fen)){
        check("State restoration - FEN loading", false);
        return;
    }

    auto originalBoard = board;
    auto originalHistory = positionHistory;

    bool originalTurn = whiteToMove;

    bool originalWK = whiteKingSideCastle;
    bool originalWQ = whiteQueenSideCastle;
    bool originalBK = blackKingSideCastle;
    bool originalBQ = blackQueenSideCastle;

    int originalEP = enPassantTarget;
    int originalHalfmove = halfmoveClock;
    int originalFullmove = fullmoveNumber;

    auto originalHash = computeZobristHash();
    int originalEval = evaluate();

    auto verify = [&](string name){

        check(name + " - Board", board == originalBoard);

        check(name + " - Side to move",
              whiteToMove == originalTurn);

        check(name + " - Castling rights",
              whiteKingSideCastle == originalWK &&
              whiteQueenSideCastle == originalWQ &&
              blackKingSideCastle == originalBK &&
              blackQueenSideCastle == originalBQ);

        check(name + " - En passant",
              enPassantTarget == originalEP);

        check(name + " - Move counters",
              halfmoveClock == originalHalfmove &&
              fullmoveNumber == originalFullmove);

        check(name + " - Zobrist hash",
              computeZobristHash() == originalHash);

        check(name + " - Position history",
              positionHistory == originalHistory);

        check(name + " - Evaluation",
              evaluate() == originalEval);
    };

    minimax(3);
    verify("Minimax");

    negamax(3);
    verify("Negamax");

    findBestMove(3);
    verify("Best move MM");

    findBestMoveNegamax(3);
    verify("Best move NM");
}

int main(){

    initZobrist();
    initBoard();
    resetPositionHistory();

    cout << "\n===== CAPTURE TESTS =====\n";

    testBestMove(
        "White captures free queen",
        "4k3/8/8/3q4/8/8/8/3RK3 w - - 0 1",
        1, "d1d5"
    );

    testBestMove(
        "Black captures free queen",
        "3rk3/8/8/8/3Q4/8/8/4K3 b - - 0 1",
        1, "d8d4"
    );

    cout << "\n===== CHECKMATE TESTS =====\n";

    testBestMove(
        "White mate in one",
        "7k/8/5KQ1/8/8/8/8/8 w - - 0 1",
        1, "g6g7"
    );

    testBestMove(
        "Black mate in one",
        "8/8/8/8/8/5kq1/8/7K b - - 0 1",
        1, "g3g2"
    );

    cout << "\n===== TERMINAL POSITIONS =====\n";

    testTerminal(
        "White wins",
        "7k/6Q1/5K2/8/8/8/8/8 b - - 0 1",
        100000, -100000
    );

    testTerminal(
        "Black wins",
        "8/8/8/8/8/5k2/6q1/7K w - - 0 1",
        -100000, -100000
    );

    testTerminal(
        "Stalemate",
        "7k/5Q2/6K1/8/8/8/8/8 b - - 0 1",
        0, 0
    );

    testTerminal(
        "Insufficient material",
        "4k3/8/8/8/8/8/8/4K3 w - - 0 1",
        0, 0
    );

    testTerminal(
        "Seventy-five-move draw",
        "4k3/8/8/8/8/8/8/R3K3 w - - 150 80",
        0, 0
    );

    cout << "\n===== ALGORITHM AGREEMENT =====\n";

    testAgreement(
        "White to move",
        "4k3/8/8/8/8/8/8/R3K3 w - - 0 1"
    );

    testAgreement(
        "Black to move",
        "4k3/8/8/8/8/8/8/R3K3 b - - 0 1"
    );

    cout << "\n===== STATE RESTORATION =====\n";

    testStateRestoration();

    cout << "\n=============================\n";
    cout << "Passed: " << passed << '\n';
    cout << "Failed: " << failed << '\n';
    cout << "Total:  " << passed + failed << '\n';
    cout << "=============================\n";

    return failed == 0 ? 0 : 1;
}