#pragma once

enum Pieces{
    WHITE_PAWN = 1,
    WHITE_KNIGHT = 2,
    WHITE_BISHOP = 3,
    WHITE_ROOK = 4,
    WHITE_QUEEN = 5,
    WHITE_KING = 6,
    BLACK_PAWN = -1,
    BLACK_KNIGHT = -2,
    BLACK_BISHOP = -3,
    BLACK_ROOK = -4,
    BLACK_QUEEN = -5,
    BLACK_KING = -6,
    EMPTY = 0
};

enum GameResult{
    ONGOING,
    WHITE_WINS,
    BLACK_WINS,
    DRAW_STALEMATE,
    DRAW_INSUFFICIENT_MATERIAL,
    DRAW_SEVENTY_FIVE_MOVE,
    DRAW_FIVEFOLD_REPETITION,
    DRAW_FIFTY_MOVE,
    DRAW_THREEFOLD_REPETITION
};

struct Move{
    int from;
    int to;
    int promotion = EMPTY;
};

struct UndoState{
    int movedPiece;
    int capturedPiece;

    bool whiteKingSideCastle;
    bool whiteQueenSideCastle;
    bool blackKingSideCastle;
    bool blackQueenSideCastle;

    bool whiteToMove;

    int enPassantTarget;
    int capturedSquare;

    int halfmoveClock;
    int fullmoveNumber;
};
