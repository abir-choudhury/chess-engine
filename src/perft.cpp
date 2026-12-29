#include "perft.h"
#include "board.h"
#include "move.h"
#include "movegen.h"
#include <cstdint>
#include <chrono>
#include <iostream>
#include <vector>

using namespace std;

uint64_t perft(int depth){
    if(depth == 0){
        return 1;
    }

    uint64_t nodes = 0;

    vector<Move> moves = generateLegalMoves(whiteToMove);

    for(const Move& move : moves){
        UndoState state = applyMove(move);
        
        nodes += perft(depth - 1);

        undoMove(move, state);
    }

    return nodes;
}

void perftDivide(int depth){
    if(depth <= 0){
        return;
    }

    uint64_t totalNodes = 0;

    vector<Move> moves = generateLegalMoves(whiteToMove);

    for(const Move& move : moves){
        UndoState state = applyMove(move);

        uint64_t nodes = perft(depth - 1);

        undoMove(move, state);

        cout << indexToSqr(move.from)
            << indexToSqr(move.to);

        if(move.promotion != EMPTY){
            cout << pieceToChar(-move.promotion);
        }

        cout << ": " << nodes << '\n';

        totalNodes += nodes;
    }

    cout << "\nTotal Nodes : " << totalNodes << '\n';
}

void benchmarkPerft(int depth){
    if(depth < 0){
        return;
    }

    auto start = chrono::steady_clock::now();

    uint64_t nodes = perft(depth);

    auto end = chrono::steady_clock::now();

    double seconds = chrono::duration<double>(end - start).count();

    cout << "Depth: " << depth << '\n';
    cout << "Nodes: " << nodes << '\n';
    cout << "Time: " << seconds << "seconds\n";

    if(seconds > 0){
        cout << "NPS: "
            << static_cast<uint64_t>(nodes / seconds)
            <<'\n';
    }
}
