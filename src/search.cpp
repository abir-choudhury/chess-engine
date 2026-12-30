#include "search.h"
#include "board.h"
#include "move.h"
#include "movegen.h"
#include "evaluation.h"
#include "game.h"
#include <algorithm>
#include <vector>

using namespace std;

constexpr int INF = 1000000;
constexpr int MATE_SCORE = 100000;

// Minimax, negamax and alpha-beta search will go here.
int minimax(int depth){
    vector<Move> moves = generateLegalMoves(whiteToMove);

    if(moves.empty()){
        if(isInCheck(whiteToMove)){
            if(whiteToMove){
                return -MATE_SCORE;
            }
            else{
                return +MATE_SCORE;
            }
        }
        return 0;
    }

    if(isInsufficientMaterial() || isSeventyFiveMoveDraw()){
        return 0;
    }

    if(depth == 0){
        return evaluate();
    }

    if(whiteToMove){
        int bestScore = -INF;
        
        for(const Move& move : moves){
            UndoState state = applyMove(move);

            int score = minimax(depth - 1);

            undoMove(move, state);

            bestScore = max(bestScore, score);
        }
        return bestScore;
    }
    else{
        int bestScore = +INF;
        for(const Move& move : moves){
            UndoState state = applyMove(move);

            int score = minimax(depth - 1);

            undoMove(move, state);

            bestScore = min(bestScore, score);
        }
        return bestScore;
    }
}

Move findBestMove(int depth){
    Move bestMove = {-1, -1};

    if(depth <= 0){
        return bestMove;
    }

    vector<Move> moves = generateLegalMoves(whiteToMove);

    bool maximizing = whiteToMove;

    int bestScore = maximizing ? -INF : INF;
    for(const Move& move : moves){
        UndoState state = applyMove(move);

        int score = minimax(depth - 1);

        undoMove(move, state);

        if(maximizing && score > bestScore){
            bestScore = score;
            bestMove = move;
        }
        else if(!maximizing && score < bestScore){
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}

int negamax(int depth){
    vector<Move> moves = generateLegalMoves(whiteToMove);

    if(moves.empty()){
        if(isInCheck(whiteToMove)){
            return -MATE_SCORE;
        }
        return 0;
    }

    if(isInsufficientMaterial() || isSeventyFiveMoveDraw()){
        return 0;
    }

    if(depth == 0){
        return whiteToMove ? evaluate() : -evaluate();
    }

    int bestScore = -INF;

    for(const Move& move : moves){
        UndoState state = applyMove(move);
        int score = -negamax(depth - 1);
        undoMove(move, state);
        bestScore = max(bestScore, score);
    }

    return bestScore;
}

Move findBestMoveNegamax(int depth){
    Move bestMove = {-1, -1};

    if(depth <= 0){
        return bestMove;
    }

    int bestScore = -INF;

    vector<Move> moves = generateLegalMoves(whiteToMove);

    for(const Move& move : moves){
        UndoState state = applyMove(move);

        int score = -negamax(depth - 1);

        undoMove(move, state);

        if(score > bestScore){
            bestScore = score;
            bestMove = move;
        }
    }

    return bestMove;
}