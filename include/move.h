#pragma once

#include <string>
#include "types.h"

Move parseMove(std::string input);
void updateCastlingRights(const Move& move, int piece, int captured);
UndoState applyMove(const Move& move);
void undoMove(const Move& move, const UndoState& state);
bool makeMove(const Move& move);
