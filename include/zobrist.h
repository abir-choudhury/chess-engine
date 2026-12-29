#pragma once

#include <cstdint>
#include <unordered_map>
#include "types.h"

extern std::uint64_t zobristPieces[12][64];
extern std::uint64_t zobristCastling[16];
extern std::uint64_t zobristEnPassant[8];
extern std::uint64_t zobristSideToMove;
extern std::unordered_map<std::uint64_t, int> positionHistory;

void initZobrist();
int pieceToZobristIndex(int piece);
int getCastlingMask();
bool hasLegalEnPassant();
std::uint64_t computeZobristHash();
void recordPosition();
void resetPositionHistory();
bool canClaimThreefoldDraw();
bool isFivefoldRepetitionDraw();
