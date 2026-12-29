#include "move.h"
#include "board.h"
#include "movegen.h"
#include "zobrist.h"
#include <string>
#include <cstdlib>
#include <iostream>

using namespace std;

Move parseMove(string input){
    Move move;
    if(input.length() != 4 && input.length() != 5){
        return {-1, -1};
    }
    string src = input.substr(0, 2);
    string dest = input.substr(2, 2);

    move.from = sqrToIndex(src);
    move.to = sqrToIndex(dest);

    if(move.from == -1 || move.to == -1){
        return {-1, -1};
    }

    if(input.length() == 5){
        switch (input[4])
        {
        case 'q':
            move.promotion = WHITE_QUEEN;
            break;
        case 'r':
            move.promotion = WHITE_ROOK;
            break;
        case 'b':
            move.promotion = WHITE_BISHOP;
            break;
        case 'n':
            move.promotion = WHITE_KNIGHT;
            break;
        default:
            return {-1, -1};
        }
    }

    return move;
}

void updateCastlingRights(const Move& move, int piece, int captured){
    if(piece == WHITE_KING){
        whiteKingSideCastle = false;
        whiteQueenSideCastle = false;
    }
    
    if(piece == BLACK_KING){
        blackKingSideCastle = false;
        blackQueenSideCastle = false;
    }
    
    if(piece == WHITE_ROOK){
        if(move.from == 63){
            whiteKingSideCastle = false;
        }
        if(move.from == 56){
            whiteQueenSideCastle = false;
        }
    }
    
    if(piece == BLACK_ROOK){
        if(move.from == 7){
            blackKingSideCastle = false;
        }
        if(move.from == 0){
            blackQueenSideCastle = false;
        }
    }
    
    if(captured == WHITE_ROOK){
        if(move.to == 63){
            whiteKingSideCastle = false;
        }
        if(move.to == 56){
            whiteQueenSideCastle = false;
        }
    }

    if(captured == BLACK_ROOK){
        if(move.to == 7){
            blackKingSideCastle = false;
        }
        if(move.to == 0){
            blackQueenSideCastle = false;
        }
    }
}

UndoState applyMove(const Move& move){
    UndoState state;

    state.movedPiece = board[move.from];
    state.capturedPiece = board[move.to];
    
    state.whiteKingSideCastle = whiteKingSideCastle;
    state.whiteQueenSideCastle = whiteQueenSideCastle;
    state.blackKingSideCastle = blackKingSideCastle;
    state.blackQueenSideCastle = blackQueenSideCastle;
    
    state.whiteToMove = whiteToMove;
    
    state.enPassantTarget = enPassantTarget;
    state.capturedSquare = move.to;

    state.halfmoveClock = halfmoveClock;
    state.fullmoveNumber = fullmoveNumber;

    int piece = state.movedPiece;
    
    if(abs(piece) == WHITE_PAWN &&
       move.to == enPassantTarget &&
       board[move.to] == EMPTY &&
       move.from % 8 != move.to % 8){

        int direction = (piece > 0) ? -1 : 1;

        state.capturedSquare = move.to - direction * 8;
        state.capturedPiece = board[state.capturedSquare];

        board[state.capturedSquare] = EMPTY;
    }

    if(move.promotion != EMPTY){
        int sign = (piece > 0) ? 1 : -1;
        board[move.to] = sign * move.promotion;
    }
    else{
        board[move.to] = piece;
    }
    board[move.from] = EMPTY;
    
    if(abs(piece) == WHITE_KING && abs(move.to - move.from) == 2){
        int rookFrom;
        int rookTo;
        
        if(move.to > move.from){
            rookFrom = move.from + 3;
            rookTo = move.from + 1;
        }
        else{
            rookFrom = move.from - 4;
            rookTo = move.from - 1; 
        }
        board[rookTo] = board[rookFrom];
        board[rookFrom] = EMPTY;
    }
    
    enPassantTarget = -1;

    if(abs(piece) == WHITE_PAWN &&
       abs(move.to - move.from) == 16){

        enPassantTarget = (move.from + move.to) / 2;
    }

    updateCastlingRights(move, piece, state.capturedPiece);
    
    if(abs(piece) == WHITE_PAWN || state.capturedPiece != EMPTY){
        halfmoveClock = 0;
    }
    else{
        halfmoveClock += 1;
    }

    if(!whiteToMove){
        fullmoveNumber += 1;
    }

    whiteToMove = !whiteToMove;
    
    return state;
}

void undoMove(const Move& move, const UndoState& state){
    int piece = state.movedPiece;
    
    board[move.from] = state.movedPiece;
    board[move.to] = EMPTY;
    board[state.capturedSquare] = state.capturedPiece; 
    
    if(abs(piece) == WHITE_KING && abs(move.to - move.from) == 2){
        int rookFrom;
        int rookTo;
        
        if(move.to > move.from){
            rookFrom = move.from + 3;
            rookTo = move.from + 1;
        }
        else{
            rookFrom = move.from - 4;
            rookTo = move.from - 1;
        }
        
        board[rookFrom] = board[rookTo];
        board[rookTo] = EMPTY;
    }
    
    whiteKingSideCastle = state.whiteKingSideCastle;
    whiteQueenSideCastle = state.whiteQueenSideCastle;
    blackKingSideCastle = state.blackKingSideCastle;
    blackQueenSideCastle = state.blackQueenSideCastle;
    
    enPassantTarget = state.enPassantTarget;

    whiteToMove = state.whiteToMove;

    halfmoveClock = state.halfmoveClock;
    fullmoveNumber = state.fullmoveNumber;
    
}

bool makeMove(const Move& move){

    if(move.from < 0 || move.from >= 64 ||
       move.to < 0 || move.to >= 64){
        return false;
    }

    if(move.from == move.to){
        return false;
    }

    int piece = board[move.from];
    int target = board[move.to];

    if(piece == EMPTY){
        return false;
    }

    if(whiteToMove && piece < 0){
        return false;
    }

    if(!whiteToMove && piece > 0){
        return false;
    }

    if(piece * target > 0){
        return false;
    }

    if(abs(target) == WHITE_KING){
        return false;
    }

    if(!isPseudoLegalMoves(move)){
        return false;
    }

    UndoState state = applyMove(move);

    if(isInCheck(state.whiteToMove)){
        undoMove(move, state);

        cout << "ILLEGAL MOVE! King would be in check\n";

        return false;
    }
    recordPosition();
    return true;
}
