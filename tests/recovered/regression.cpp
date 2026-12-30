#include "board.h"
#include "move.h"
#include "movegen.h"
#include "zobrist.h"
#include "game.h"
#include "perft.h"
#include <iostream>
#include <cstdlib>
#include <array>
#include <string>

using namespace std;

void check(bool ok, const string& name){
    if(!ok){
        cerr << "FAIL: " << name << '\n';
        exit(1);
    }
}

void fresh(){
    initBoard();
    resetPositionHistory();
}

void play(const string& input){
    check(makeMove(parseMove(input)), "legal move " + input);
}

int main(){
    initZobrist();
    fresh();
    const uint64_t expected[] = {1,20,400,8902,197281,4865609};
    for(int d=0; d<=5; ++d){
        check(perft(d)==expected[d], "starting perft depth " + to_string(d));
    }
    cout << "PASS: starting perft depths 0-5\n";

    struct PositionTest { const char* fen; uint64_t nodes; };
    const PositionTest positions[] = {
        {"r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",4085603},
        {"8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",43238},
        {"r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1",422333},
        {"rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8",2103487},
        {"r4rk1/1pp1qppp/p1np1n2/2b1p1B1/2B1P1b1/P1NP1N2/1PP1QPPP/R4RK1 w - - 0 10",3894594}
    };
    for(const auto& p : positions){
        check(loadFen(p.fen), "load standard test position");
        auto oldBoard=board;
        auto oldHistory=positionHistory;
        auto oldHash=computeZobristHash();
        auto oldClock=halfmoveClock;
        auto oldMove=fullmoveNumber;
        auto oldSide=whiteToMove;
        auto oldEP=enPassantTarget;
        auto oldRights=getCastlingMask();
        check(perft(4)==p.nodes, "standard position depth 4");
        check(board==oldBoard && positionHistory==oldHistory &&
              computeZobristHash()==oldHash && halfmoveClock==oldClock &&
              fullmoveNumber==oldMove && whiteToMove==oldSide &&
              enPassantTarget==oldEP && getCastlingMask()==oldRights, "perft state restoration");
        check(!loadFen("8/8/8/8/8/8/8/8 w - - 0 1") &&
              board==oldBoard && positionHistory==oldHistory && computeZobristHash()==oldHash,
              "invalid FEN preserves position");
    }
    cout << "PASS: five standard positions at depth 4; state restoration; invalid FEN\n";

    fresh();
    for(int i=1; i<=4; ++i){
        play("g1f3"); play("g8f6"); play("f3g1"); play("f6g8");
        check(canClaimThreefoldDraw()==(i>=2), "threefold threshold");
        check(isFivefoldRepetitionDraw()==(i>=4), "fivefold threshold");
    }
    check(getGameResult()==DRAW_FIVEFOLD_REPETITION, "automatic fivefold");
    check(halfmoveClock==16 && fullmoveNumber==9, "move counters");
    check(loadFen("4k3/8/8/8/8/8/8/R3K3 w - - 99 50"), "50 move FEN");
    play("a1a2");
    check(canClaimFiftyMoveDraw() && getGameResult()==ONGOING, "50 move claim");
    check(loadFen("4k3/8/8/8/8/8/8/R3K3 w - - 149 75"), "75 move FEN");
    play("a1a2");
    check(getGameResult()==DRAW_SEVENTY_FIVE_MOVE, "75 move automatic draw");
    check(loadFen("4k3/8/8/8/8/8/8/4K3 w - - 0 1"), "material FEN");
    check(getGameResult()==DRAW_INSUFFICIENT_MATERIAL, "insufficient material");
    check(loadFen("7k/6Q1/6K1/8/8/8/8/8 b - - 150 75"), "mate FEN");
    check(getGameResult()==WHITE_WINS, "mate priority");
    check(loadFen("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1"), "stalemate FEN");
    check(getGameResult()==DRAW_STALEMATE, "stalemate");
    cout << "PASS: repetition, move counters, draw rules and mate priority\n";

    fresh();
    play("e2e4"); play("a7a6"); play("e4e5"); play("d7d5");
    check(hasLegalEnPassant(), "available en passant");
    play("e5d6");
    check(board[sqrToIndex("d5")]==EMPTY && board[sqrToIndex("d6")]==WHITE_PAWN && halfmoveClock==0, "en passant");
    check(loadFen("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1"), "castle FEN");
    play("e1g1"); play("e8c8");
    check(board[62]==WHITE_KING && board[61]==WHITE_ROOK && board[2]==BLACK_KING && board[3]==BLACK_ROOK && getCastlingMask()==0, "castling");
    check(loadFen("4k3/P7/8/8/8/8/8/4K3 w - - 0 1"), "promotion FEN");
    check(!makeMove(parseMove("a7a8")), "reject promotion without piece");
    play("a7a8n");
    check(board[0]==WHITE_KNIGHT, "underpromotion");
    cout << "PASS: en passant, castling and promotion\nAll regression tests passed.\n";
}
