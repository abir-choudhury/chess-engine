#pragma once

#include <cstdint>
#include "types.h"

std::uint64_t perft(int depth);
void perftDivide(int depth);
void benchmarkPerft(int depth);
