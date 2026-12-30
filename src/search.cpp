#include "search.h"
#include "board.h"
#include "move.h"
#include "movegen.h"
#include "evaluation.h"
#include "game.h"
#include "zobrist.h"
#include <algorithm>
#include <cstdlib>
#include <array>
#include <utility>
#include <vector>
#include <cstdint>

using namespace std;

constexpr int INF = 1000000;
constexpr int MATE_SCORE = 100000;
constexpr int MAX_PLY = 128;

// Internal move-ordering helpers; no header changes required.
namespace {
constexpr array<int, 7> orderingValues = {0, 100, 320, 330, 500, 900, 20000};

int scoreMove(const Move& move){
    int attacker = board[move.from];
    int victim = board[move.to];

    // En passant captures a pawn outside the destination square.
    if(abs(attacker) == WHITE_PAWN && victim == EMPTY &&
       move.to == enPassantTarget && move.from % 8 != move.to % 8){
        victim = WHITE_PAWN;
    }

    int score = 0;
    if(victim != EMPTY){
        score += 20000 + 16 * orderingValues[abs(victim)]
                 - orderingValues[abs(attacker)];
    }
    if(move.promotion != EMPTY){
        score += 50000 + orderingValues[abs(move.promotion)];
    }
    return score;
}

void orderMoves(vector<Move>& moves){
    if(moves.size() < 2) return;

    // Score once per move, rather than repeatedly inside the comparator.
    vector<pair<int, Move>> ranked;
    ranked.reserve(moves.size());
    bool hasPriority = false;
    for(const Move& move : moves){
        int score = scoreMove(move);
        ranked.emplace_back(score, move);
        if(score != 0) hasPriority = true;
    }
    if(!hasPriority) return;

    stable_sort(ranked.begin(), ranked.end(),
        [](const auto& a, const auto& b){ return a.first > b.first; });
    for(size_t i = 0; i < moves.size(); ++i){
        moves[i] = ranked[i].second;
    }
}
} // namespace

// Minimax, negamax and alpha-beta search.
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

bool isTacticalMove(const Move& move){
    if(board[move.to] != EMPTY){
        return true;
    }
    if(move.promotion != EMPTY){
        return true;
    }

    if(abs(board[move.from]) == WHITE_PAWN &&
        move.to == enPassantTarget &&
        move.from % 8 != move.to % 8){
            return true;
    }

    return false;
}

uint64_t pushSearchPosition(){
    uint64_t hash = computeZobristHash();
    positionHistory[hash]++;
    return hash;
}

void popSearchPosition(uint64_t hash){
    positionHistory[hash]--;

    if(positionHistory[hash] == 0){
        positionHistory.erase(hash);
    }
}

bool isSearchRepetition(){
    uint64_t hash = computeZobristHash();

    auto it = positionHistory.find(hash);

    if(it != positionHistory.end()){
        return it->second >= 3;
    }

    return false;
}

int quiescence(int alpha, int beta, int ply){
    vector<Move> moves = generateLegalMoves(whiteToMove);
    bool inCheck = isInCheck(whiteToMove);

    if(moves.empty()){
        if(inCheck){
            return -MATE_SCORE + ply;
        }
        return 0;
    }

    if(isInsufficientMaterial()||isSeventyFiveMoveDraw()||isSearchRepetition()){
        return 0;
    }

    if(ply >= MAX_PLY){
        return whiteToMove ? evaluate() : -evaluate();
    }
    
    int bestScore = -INF;
    
    if(!inCheck){
        int standPat = whiteToMove ? evaluate() : -evaluate();
        
        bestScore = standPat;
        
        if(standPat >= beta){
            return standPat;
        }
        
        alpha = max(alpha, standPat);
        
        moves.erase(
            remove_if(moves.begin(), moves.end(),
            [](const Move& move){
                return !isTacticalMove(move);
            }),
            moves.end()
        );
    }
    
    orderMoves(moves);

    for(const Move& move : moves){
        UndoState state = applyMove(move);
        uint64_t hash = pushSearchPosition();
        int score = -quiescence(-beta, -alpha, ply + 1);
        popSearchPosition(hash);
        undoMove(move, state);

        bestScore = max(bestScore, score);
        alpha = max(alpha, score);

        if(alpha >= beta){
            break;
        }
    }

    return bestScore;
}

int alphaBeta(int depth, int alpha, int beta, int ply){
    vector<Move> moves = generateLegalMoves(whiteToMove);

    if(moves.empty()){
        if(isInCheck(whiteToMove)){
            return -MATE_SCORE + ply;
        }
        return 0;
    }

    if(ply >= MAX_PLY){
        return whiteToMove ? evaluate() : -evaluate();
    }

    if(isInsufficientMaterial()||isSeventyFiveMoveDraw()||isSearchRepetition()){
        return 0;
    }

    if(depth == 0){
        return quiescence(alpha, beta, ply);
    }

    orderMoves(moves);

    int bestScore = -INF;

    for(const Move& move : moves){
        UndoState state = applyMove(move);
        uint64_t hash = pushSearchPosition();
        int score = -alphaBeta(depth - 1, -beta, -alpha, ply + 1);
        popSearchPosition(hash);
        undoMove(move, state);

        bestScore = max(bestScore, score);
        alpha = max(alpha, score);

        if(alpha >= beta){
            break;
        }
    }

    return bestScore;
}

Move findBestMoveAlphaBeta(int depth){
    Move bestMove = {-1, -1};

    if(depth <= 0){
        return bestMove;
    }

    int bestScore = -INF;
    int alpha = -INF;
    int beta = INF;

    vector<Move> moves = generateLegalMoves(whiteToMove);
    orderMoves(moves);

    for(const Move& move : moves){
        UndoState state = applyMove(move);
        uint64_t hash = pushSearchPosition();
        int score = -alphaBeta(depth - 1, -beta, -alpha, 1);
        popSearchPosition(hash);
        undoMove(move, state);

        if(score > bestScore){
            bestScore = score;
            bestMove = move;
        }

        alpha = max(alpha, score);
    }

    return bestMove;
}
