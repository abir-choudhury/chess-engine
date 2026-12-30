#pragma once
#include "board.h"
#include "move.h"
#include "movegen.h"
#include "zobrist.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>
#include <string>
#include <vector>

inline void check(bool ok, const std::string& name){
    if(!ok){
        std::cerr << "[FAIL] " << name << '\n';
        std::exit(1);
    }
    std::cout << "[PASS] " << name << '\n';
}

inline void fresh(){
    initBoard();
    resetPositionHistory();
}

inline void setup(){
    initZobrist();
    fresh();
}

inline void fen(const std::string& value){
    check(loadFen(value), "load FEN: " + value);
}

inline void play(const std::string& value){
    check(makeMove(parseMove(value)), "legal move " + value);
}

inline std::string moveToString(const Move& move){
    if(move.from < 0 || move.from >= 64 || move.to < 0 || move.to >= 64) return "none";
    std::string s = indexToSqr(move.from) + indexToSqr(move.to);
    if(move.promotion != EMPTY) s += pieceToChar(-std::abs(move.promotion));
    return s;
}

inline bool containsMove(const std::vector<Move>& moves, const std::string& notation){
    return std::any_of(moves.begin(), moves.end(), [&](const Move& move){
        return moveToString(move) == notation;
    });
}

struct Snapshot{
    decltype(board) squares = board;
    decltype(positionHistory) history = positionHistory;
    bool turn = whiteToMove;
    int castle = getCastlingMask();
    int ep = enPassantTarget;
    int half = halfmoveClock;
    int full = fullmoveNumber;
    std::uint64_t hash = computeZobristHash();

    bool unchanged() const{
        return squares == board && history == positionHistory &&
            turn == whiteToMove && castle == getCastlingMask() &&
            ep == enPassantTarget && half == halfmoveClock &&
            full == fullmoveNumber && hash == computeZobristHash();
    }
};
