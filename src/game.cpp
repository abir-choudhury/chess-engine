#include "game.h"
#include "board.h"
#include "movegen.h"
#include "zobrist.h"
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

bool canClaimFiftyMoveDraw(){
    return halfmoveClock >= 100;
}

bool isSeventyFiveMoveDraw(){
    return halfmoveClock >= 150;
}

bool isInsufficientMaterial(){
    int knights = 0;
    int bishops = 0;
    int lightBishops = 0;
    int darkBishops = 0;

    for(int i = 0; i < 64; i++){
        int piece = abs(board[i]);

        if(piece == EMPTY || piece == WHITE_KING){
            continue;
        }

        if(piece == WHITE_PAWN ||
           piece == WHITE_ROOK ||
           piece == WHITE_QUEEN){
            return false;
        }

        if(piece == WHITE_KNIGHT){
            knights++;
        }

        if(piece == WHITE_BISHOP){
            bishops++;

            int row = i / 8;
            int col = i % 8;

            if((row + col) % 2 == 0){
                lightBishops++;
            }
            else{
                darkBishops++;
            }
        }
    }

    // King vs King, King + Knight, or King + Bishop
    if(knights + bishops <= 1){
        return true;
    }

    // All remaining bishops occupy the same square colour
    if(knights == 0 && 
       (lightBishops == 0 || darkBishops == 0)){
        return true;
    }

    return false;
}

GameResult getGameResult(){
    vector<Move> moves = generateLegalMoves(whiteToMove);
    
    if(moves.empty()){
        if(isInCheck(whiteToMove)){
            if(whiteToMove){
                return BLACK_WINS;
            }
            else{
                return WHITE_WINS;
            }
        }

        return DRAW_STALEMATE;
    }
    if(isInsufficientMaterial()){
        return DRAW_INSUFFICIENT_MATERIAL;
    }
    if(isSeventyFiveMoveDraw()){
        return DRAW_SEVENTY_FIVE_MOVE;
    }
    if(isFivefoldRepetitionDraw()){
        return DRAW_FIVEFOLD_REPETITION;
    }

    return ONGOING;
}

void printGameResult(GameResult result){
    switch(result){
        case WHITE_WINS:
            cout << "\nCHECKMATE! White wins!\n";
            break;

        case BLACK_WINS:
            cout << "\nCHECKMATE! Black wins!\n";
            break;

        case DRAW_STALEMATE:
            cout << "\nDRAW! Stalemate.\n";
            break;

        case DRAW_INSUFFICIENT_MATERIAL:
            cout << "\nDRAW! Insufficient material.\n";
            break;

        case DRAW_SEVENTY_FIVE_MOVE:
            cout << "\nDRAW! Seventy-five-move rule.\n";
            break;

        case DRAW_FIVEFOLD_REPETITION:
            cout << "\nDRAW! Fivefold repetition.\n";
            break;

        case DRAW_FIFTY_MOVE:
            cout << "\nDRAW! Fifty-move rule claimed.\n";
            break;

        case DRAW_THREEFOLD_REPETITION:
            cout << "\nDRAW! Threefold repetition claimed.\n";
            break;

        case ONGOING:
            return;
    }
}
