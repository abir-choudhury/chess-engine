#include "board.h"
#include "movegen.h"
#include "move.h"
#include "zobrist.h"
#include "game.h"
#include "perft.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main(){
    initZobrist();
    initBoard();
    resetPositionHistory();
    printBoard();

    string input;

    while(true){

        // Game result detection
        GameResult result = getGameResult();

        if(result != ONGOING){
            printGameResult(result);
            break;
        }

        // Current position information
        bool inCheck = isInCheck(whiteToMove);
        vector<Move> legalMoves = generateLegalMoves(whiteToMove);

        cout << "\n" << (whiteToMove ? "White" : "Black")
             << " to move.\n";

        cout << "Available legal moves: "
             << legalMoves.size() << '\n';

        if(inCheck){
            cout << "CHECK! Your king is under attack.\n";
        }

        // Draw claim availability
        if(canClaimFiftyMoveDraw()){
            cout << "Fifty-move draw available. Type 'claim'.\n";
        }

        if(canClaimThreefoldDraw()){
            cout << "Threefold repetition draw available. Type 'claim'.\n";
        }

        // Input
        cout << "Enter move: ";

        if(!(cin >> input)){
            break;
        }

        // Exit command
        if(input == "exit"){
            break;
        }

        // Perft benchmark
        if(input == "perft"){
            int depth;

            if(!(cin >> depth)){
                break;
            }

            if(depth < 0){
                cout << "Invalid depth!\n";
                continue;
            }

            benchmarkPerft(depth);
            continue;
        }

        // Perft divide
        if(input == "divide"){
            int depth;

            if(!(cin >> depth)){
                break;
            }

            if(depth <= 0){
                cout << "Invalid depth!\n";
                continue;
            }

            perftDivide(depth);
            continue;
        }

        // FEN loader
        if(input == "fen"){
            string fen;
            getline(cin >> ws, fen);

            if(loadFen(fen)){
                cout << "FEN loaded successfully!\n";
                printBoard();
            }
            else{
                cout << "Invalid FEN!\n";
            }

            continue;
        }

        // Draw claim
        if(input == "claim"){

            if(canClaimFiftyMoveDraw()){
                printGameResult(DRAW_FIFTY_MOVE);
                break;
            }

            if(canClaimThreefoldDraw()){
                printGameResult(DRAW_THREEFOLD_REPETITION);
                break;
            }

            cout << "No valid draw claim available!\n";
            continue;
        }

        // Normal move handling
        Move move = parseMove(input);

        if(makeMove(move)){
            printBoard();
        }
        else{
            cout << "Invalid move!\n";
        }
    }

    return 0;
}
