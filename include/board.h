#pragma once

#include <array>
#include <string>
#include "types.h"

extern std::array<int, 64> board;
extern bool whiteKingSideCastle, whiteQueenSideCastle, blackKingSideCastle, blackQueenSideCastle, whiteToMove;
extern int enPassantTarget, halfmoveClock, fullmoveNumber;
extern std::array<int, 8> backRank;

void initBoard();
char pieceToChar(int piece);
int charToPiece(char c);
void printBoard();
int sqrToIndex(std::string square);
std::string indexToSqr(int index);
bool loadFen(const std::string& fen);
