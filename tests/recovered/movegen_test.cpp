// Reconstructed isolated piece-generator mains (not full-game positions).
#include "test_helpers.h"
#include <initializer_list>

void expectMoves(const std::string& title, const std::vector<Move>& moves,
                 std::initializer_list<std::string> expected){
    std::cout << "\n" << title << ":\n";
    for(const auto& move : moves) std::cout << moveToString(move) << '\n';
    check(moves.size() == expected.size() &&
          std::all_of(expected.begin(), expected.end(), [&](const std::string& move){
              return containsMove(moves, move);
          }), title + " expected targets");
}

int main(){
    setup();
    expectMoves("Starting g1 knight", generateKnightMoves(sqrToIndex("g1")), {"g1f3","g1h3"});
    check(generateRookMoves(sqrToIndex("a1")).empty(), "starting rook blocked");
    check(generateBishopMoves(sqrToIndex("c1")).empty(), "starting bishop blocked");
    check(generateQueenMoves(sqrToIndex("d1")).empty(), "starting queen blocked");
    expectMoves("Starting e2 pawn", generatePawnMoves(sqrToIndex("e2")), {"e2e3","e2e4"});
    check(generatePseudoLegalMoves(true).size() == 20, "starting white pseudo-legal count");

    int s=sqrToIndex("e4");
    board.fill(EMPTY);
    board[s]=WHITE_ROOK;
    board[sqrToIndex("e6")]=WHITE_PAWN;
    board[sqrToIndex("c4")]=BLACK_PAWN;
    auto rook=generateRookMoves(s);
    check(rook.size()==9 && containsMove(rook,"e4c4") &&
          !containsMove(rook,"e4b4") && !containsMove(rook,"e4e6"), "rook rays and blockers");

    board.fill(EMPTY);
    board[sqrToIndex("c6")]=BLACK_PAWN;
    board[s]=WHITE_BISHOP;
    auto bishop=generateBishopMoves(s);
    check(bishop.size()==11 && containsMove(bishop,"e4c6") &&
          !containsMove(bishop,"e4b7"), "bishop captures and stops");
    board[s]=WHITE_QUEEN;
    auto queen=generateQueenMoves(s);
    check(queen.size()==25 && containsMove(queen,"e4c6") &&
          containsMove(queen,"e4e8"), "queen combined directions");

    board.fill(EMPTY);
    board[s]=WHITE_KING;
    auto king=generateKingMoves(s);
    check(king.size()==8, "king eight neighbours");
    board[sqrToIndex("d5")]=WHITE_PAWN;
    board[sqrToIndex("f5")]=BLACK_PAWN;
    king=generateKingMoves(s);
    check(king.size()==7 && containsMove(king,"e4f5"), "king occupancy");

    board.fill(EMPTY);
    board[sqrToIndex("e2")]=WHITE_PAWN;
    board[sqrToIndex("d3")]=BLACK_PAWN;
    expectMoves("White pawn capture",generatePawnMoves(sqrToIndex("e2")),
                {"e2e3","e2e4","e2d3"});
    board.fill(EMPTY);
    board[sqrToIndex("e7")]=BLACK_PAWN;
    board[sqrToIndex("f6")]=WHITE_PAWN;
    expectMoves("Black pawn capture",generatePawnMoves(sqrToIndex("e7")),
                {"e7e6","e7e5","e7f6"});
}
