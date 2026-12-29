#include "zobrist.h"
#include "board.h"
#include "movegen.h"
#include <cstdint>
#include <unordered_map>
#include <random>
#include <cstdlib>
#include <vector>

using namespace std;

uint64_t zobristPieces[12][64]{};
uint64_t zobristCastling[16]{};
uint64_t zobristEnPassant[8]{};
uint64_t zobristSideToMove = 0;

unordered_map<uint64_t, int> positionHistory;

void initZobrist(){
    mt19937_64 rng(123456789);
    
    for(int piece = 0; piece < 12; piece++){
        for(int square = 0; square < 64; square++){
            zobristPieces[piece][square] = rng();
        }
    }
    
    for(int i = 0; i < 16; i++){
        zobristCastling[i] = rng();
    }
    
    for(int i = 0; i < 8; i++){
        zobristEnPassant[i] = rng();
    }
    
    zobristSideToMove = rng();
}

int pieceToZobristIndex(int piece){
    if(piece == EMPTY || abs(piece) > 6){
        return -1;
    }

    if(piece > 0){
        return piece - 1;
    }
    else{
        return abs(piece) + 5;
    }
}

int getCastlingMask(){
    int mask = 0;

    if(whiteKingSideCastle){
        mask |= 1;
    }
    if(whiteQueenSideCastle){
        mask |= 2;
    }
    if(blackKingSideCastle){
        mask |= 4;
    }
    if(blackQueenSideCastle){
        mask |= 8;
    }

    return mask;
}

bool hasLegalEnPassant(){
    if(enPassantTarget == -1){
        return false;
    }
    vector<Move> moves = generateLegalMoves(whiteToMove);

    for(const Move& move : moves){
        if(abs(board[move.from]) == WHITE_PAWN 
        && move.to == enPassantTarget
        && board[move.to] == EMPTY
        && move.from % 8 != move.to % 8){
            return true;
        }
    }
    
    return false;
}

uint64_t computeZobristHash(){
    uint64_t hash = 0;

    for(int i = 0; i < 64; i++){
        if(board[i] == EMPTY){
            continue;
        }
        int index = pieceToZobristIndex(board[i]);
        hash ^= zobristPieces[index][i]; 
    }
    int mask = getCastlingMask();
    hash ^= zobristCastling[mask];

    if(!whiteToMove){
        hash ^= zobristSideToMove;
    }
    if(hasLegalEnPassant()){
        int file = enPassantTarget % 8;
        hash ^= zobristEnPassant[file];
    }

    return hash;
}

void recordPosition(){
    uint64_t hash = computeZobristHash();
    positionHistory[hash]++;
}

void resetPositionHistory(){
    positionHistory.clear();
    recordPosition();
}

bool canClaimThreefoldDraw(){
    uint64_t hash = computeZobristHash();
    auto it = positionHistory.find(hash);

    return it != positionHistory.end() && it->second >= 3;
}

bool isFivefoldRepetitionDraw(){
    uint64_t hash = computeZobristHash();
    auto it = positionHistory.find(hash);

    return it != positionHistory.end() && it->second >=5;
}
