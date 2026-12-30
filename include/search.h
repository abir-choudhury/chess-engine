#pragma once
#include "types.h"

int minimax(int depth);
int negamax(int depth);
Move findBestMove(int depth);
Move findBestMoveNegamax(int depth);
int alphaBeta(int depth, int alpha, int beta, int ply = 0);
Move findBestMoveAlphaBeta(int depth);