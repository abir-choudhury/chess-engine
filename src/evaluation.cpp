#include "evaluation.h"
#include "board.h"
#include <array>
#include <cstdlib>


using namespace std;
// Material evaluation and piece-square tables will go here.
const array<int, 7> pieceValues = {
    0, 100, 320, 330, 500, 900, 0
};

const array<int, 64> pawnTable = {
      0,  0,  0,  0,  0,  0,  0,  0,
     50, 50, 50, 50, 50, 50, 50, 50,
     10, 15, 20, 30, 30, 20, 15, 10,
      5, 10, 15, 25, 25, 15, 10,  5,
      0,  5, 10, 20, 20, 10,  5,  0,
      5, -5,-10,  5,  5,-10, -5,  5,
      5, 10, 10,-20,-20, 10, 10,  5,
      0,  0,  0,  0,  0,  0,  0,  0
};

const array<int, 64> knightTable = {
    -50,-40,-30,-30,-30,-30,-40,-50,
    -40,-20,  0,  0,  0,  0,-20,-40,
    -30,  0, 10, 15, 15, 10,  0,-30,
    -30,  5, 15, 20, 20, 15,  5,-30,
    -30,  0, 15, 20, 20, 15,  0,-30,
    -30,  5, 10, 15, 15, 10,  5,-30,
    -40,-20,  0,  5,  5,  0,-20,-40,
    -50,-40,-30,-30,-30,-30,-40,-50
};

const array<int, 64> bishopTable = {
    -20,-10,-10,-10,-10,-10,-10,-20,
    -10,  5,  0,  0,  0,  0,  5,-10,
    -10,  5, 10, 10, 10, 10,  5,-10,
    -10,  5, 10, 15, 15, 10,  5,-10,
    -10, 10, 10, 15, 15, 10, 10,-10,
    -10, 10, 15, 10, 10, 15, 10,-10,
    -10, 10,  5,  5,  5,  5, 10,-10,
    -20,-10,-10,-10,-10,-10,-10,-20
};

const array<int, 64> rookTable = {
      0,  0,  5, 10, 10,  5,  0,  0,
     15, 20, 20, 20, 20, 20, 20, 15,
      0,  5,  5, 10, 10,  5,  5,  0,
      0,  0,  5, 10, 10,  5,  0,  0,
      0,  0,  5, 10, 10,  5,  0,  0,
      0,  0,  5,  5,  5,  5,  0,  0,
     -5,  0,  0,  5,  5,  0,  0, -5,
     -5,  0,  5, 10, 10,  5,  0, -5
};

const array<int, 64> queenTable = {
    -20,-10,-10, -5, -5,-10,-10,-20,
    -10,  0,  5,  5,  5,  5,  0,-10,
    -10,  5,  5, 10, 10,  5,  5,-10,
     -5,  5, 10, 15, 15, 10,  5, -5,
     -5,  5, 10, 15, 15, 10,  5, -5,
    -10,  5,  5, 10, 10,  5,  5,-10,
    -10,  0,  5,  0,  0,  5,  0,-10,
    -20,-10,-10,  0,  0,-10,-10,-20
};

const array<int, 64> kingTable = {
    -50,-50,-50,-50,-50,-50,-50,-50,
    -40,-40,-40,-50,-50,-40,-40,-40,
    -30,-30,-40,-50,-50,-40,-30,-30,
    -30,-30,-40,-50,-50,-40,-30,-30,
    -20,-20,-30,-40,-40,-30,-20,-20,
    -10,-10,-20,-30,-30,-20,-10,-10,
     10, 10,  0,-20,-20,  0, 10, 10,
     20, 30, 35,  0,  0, 10, 35, 20
};

int evaluateMaterial(){
    int score = 0;

    for(int square = 0; square < 64; square++){
        int piece = board[square];

        if(piece == EMPTY){
            continue;
        }

        int value = pieceValues[abs(piece)];

        if(piece > 0){
            score += value;
        }
        else{
            score -= value;
        }
    }

    return score;
}

int mirrorSquare(int square){
    int row = square / 8;
    int col = square % 8;

    return (7 - row) * 8 + col;
}

int getPositionalValue(int piece, int square){
    if(piece == EMPTY){
        return 0;
    }
    if(piece < 0){
        square = mirrorSquare(square);
    }

    int type = abs(piece);

    switch(type){
        case 1: return pawnTable[square];
        case 2: return knightTable[square];
        case 3: return bishopTable[square];
        case 4: return rookTable[square];
        case 5: return queenTable[square];
        case 6: return kingTable[square];
    }

    return 0;
}

int evaluatePosition(){
    int score = 0;

    for(int square = 0; square < 64; square++){
        int piece = board[square];
        
        if(piece == EMPTY){
            continue;
        }

        int value = getPositionalValue(piece, square);

        if(piece > 0){
            score += value;
        }
        if(piece < 0){
            score -= value;
        }
    }

    return score;
}

int evaluate(){
    return evaluateMaterial() + evaluatePosition();
}