#pragma once

#include <vector>
#include "types.h"

std::vector<Move> generateSlidingMoves(int square, const int dr[], const int dc[], int directionCount);
std::vector<Move> generateKnightMoves(int square);
std::vector<Move> generateRookMoves(int square);
std::vector<Move> generateBishopMoves(int square);
std::vector<Move> generateQueenMoves(int square);
bool isSquareAttacked(int square, bool byWhite);
void addCastlingMoves(std::vector<Move>& moves, int square);
std::vector<Move> generateKingMoves(int square);
void addPawnMove(std::vector<Move>& moves, int from, int to);
std::vector<Move> generatePawnMoves(int square);
std::vector<Move> generatePieceMoves(int square);
bool isPseudoLegalMoves(const Move& move);
bool isInCheck(bool white);
std::vector<Move> generatePseudoLegalMoves(bool white);
std::vector<Move> generateLegalMoves(bool white);
