#include "movegen.h"
#include "board.h"
#include "move.h"
#include <vector>
#include <cstdlib>

using namespace std;

vector<Move> generateSlidingMoves(int square, const int dr[], const int dc[], int directionCount){
    vector<Move> moves;
    
    if(square < 0 || square >= 64){
        return moves;
    }
    
    int piece = board[square];
    
    if(piece == EMPTY){
        return moves;
    }
    
    int row = square / 8;
    int col = square % 8;
    
    for(int i = 0; i < directionCount; i++){
        for(int step = 1; step <= 7; step++){
            int newRow = row + dr[i] * step;
            int newCol = col + dc[i] * step;
            
            if(newRow < 0 || newRow >= 8 || newCol < 0 || newCol >= 8){
                break;
            }
            int target = newRow * 8 + newCol;
            
            if(piece * board[target] > 0){
                break;
            }
            
            moves.push_back({square, target});
            
            if(piece * board[target] < 0){
                break;
            }
        }
    }
    return moves;
}

vector<Move> generateKnightMoves(int square){
    vector<Move> moves;
    
    if(square < 0 || square >= 64){
        return moves;
    }
    
    int piece = board[square];
    
    if(piece != WHITE_KNIGHT && piece != BLACK_KNIGHT){
        return moves;
    }
    
    int row = square / 8;
    int col = square % 8;
    
    const int dr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
    const int dc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};
    
    for(int i = 0; i < 8; i++){
        int newRow = row + dr[i];
        int newCol = col + dc[i];
        
        if(newRow < 0 || newCol < 0 || newRow >= 8 || newCol >= 8){
            continue;
        }
        
        int target = newRow * 8 + newCol;
        
        if(piece * board[target] > 0){
            continue;
        }
        
        moves.push_back({square, target});
    }
    return moves;
}

vector<Move> generateRookMoves(int square){
    if(square < 0 || square >= 64){
        return {};
    }
    
    int piece = board[square];
    
    if(piece != WHITE_ROOK && piece != BLACK_ROOK){
        return {};
    }
    
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    
    return generateSlidingMoves(square, dr, dc, 4);
}

vector<Move> generateBishopMoves(int square){
    if(square < 0 || square >= 64){
        return {};
    }
    
    int piece = board[square];
    
    if(piece != WHITE_BISHOP && piece != BLACK_BISHOP){
        return {};
    }
    
    const int dr[4] = {-1, -1, 1, 1};
    const int dc[4] = {-1, 1, -1, 1};
    
    return generateSlidingMoves(square, dr, dc, 4);
}

vector<Move> generateQueenMoves(int square){
    if(square < 0 || square >= 64){
        return {};
    }
    
    int piece = board[square];
    
    if(piece != WHITE_QUEEN && piece != BLACK_QUEEN){
        return {};
    }
    
    const int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    const int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    
    return generateSlidingMoves(square, dr, dc, 8);
}

bool isSquareAttacked(int square, bool byWhite){

    if(square < 0 || square >= 64){
        return false;
    }

    int row = square / 8;
    int col = square % 8;
    int sign = byWhite ? 1 : -1;

    int pawnRow = row + sign;
    const int pawnDC[2] = {-1, 1};

    for(int i = 0; i < 2; i++){
        int pawnCol = col + pawnDC[i];
        if(pawnRow < 0 || pawnCol < 0 || pawnRow >= 8 || pawnCol >= 8){
            continue;
        }

        int target = pawnRow * 8 + pawnCol;

        if(board[target] == sign * WHITE_PAWN){
            return true;
        }
    }

    const int knightDR[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
    const int knightDC[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

    for(int i = 0; i < 8; i++){
        int newRow = row + knightDR[i];
        int newCol = col + knightDC[i];

        if(newRow < 0 || newCol < 0 || newRow >= 8 || newCol >= 8){
            continue;
        }

        int target = newRow * 8 + newCol;

        if(board[target] == sign * WHITE_KNIGHT){
            return true;
        }
    }

    const int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    const int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};

    for(int i = 0; i < 8; i++){
        int newRow = row + dr[i];
        int newCol = col + dc[i];
        
        if(newRow < 0 || newCol < 0 || newRow >= 8 || newCol >= 8){
            continue;
        }
        
        int target = newRow * 8 + newCol;

        if(board[target] == sign * WHITE_KING){
            return true;
        }
    }

    for(int i = 0; i < 8; i++){
        for(int step = 1; step <= 7; step++){
            int newRow = row + dr[i] * step;
            int newCol = col + dc[i] *step;

            if(newRow < 0 || newCol < 0 || newRow >= 8 || newCol >= 8){
                break;
            }
            int target = newRow * 8 + newCol;
            int piece = board[target];

            if(piece == EMPTY){
                continue;
            }
            if(piece == sign * WHITE_QUEEN){
                return true;
            }
            if(i < 4 && piece == sign * WHITE_ROOK){
                return true;
            }
            if(i >= 4 && piece == sign * WHITE_BISHOP){
                return true;
            }

            break;
        }
    }

    return false;
}

void addCastlingMoves(vector<Move>& moves, int square){
    if(square < 0 || square >= 64){
        return;
    }

    int piece = board[square];
    if(abs(piece) != WHITE_KING){
        return;
    }

    bool white = (piece == WHITE_KING);

    int kingHome = white ? 60 : 4;
    int rook = white ? WHITE_ROOK : BLACK_ROOK;

    bool kingside = white ? whiteKingSideCastle : blackKingSideCastle;
    bool queenside = white ? whiteQueenSideCastle : blackQueenSideCastle;

    if(square != kingHome){
        return;
    }

    if(isSquareAttacked(square, !white)){
        return;
    }

    if(kingside && 
        board[square + 3] == rook && 
        board[square + 1] == EMPTY && 
        board[square + 2] == EMPTY && 
        !isSquareAttacked(square + 1, !white) && 
        !isSquareAttacked(square + 2, !white)){
        
        moves.push_back({square, square + 2});
    }

    if(queenside && 
        board[square - 4] == rook && 
        board[square - 1] == EMPTY && 
        board[square - 2] == EMPTY && 
        board[square - 3] == EMPTY && 
        !isSquareAttacked(square - 1, !white) && 
        !isSquareAttacked(square - 2, !white)){

        moves.push_back({square, square - 2});
    }
}

vector<Move> generateKingMoves(int square){
    vector<Move> moves;
    
    if(square < 0 || square >= 64){
        return moves;
    }
    
    int piece = board[square];
    
    if(piece != WHITE_KING && piece != BLACK_KING){
        return moves;
    }
    
    int row = square / 8;
    int col = square % 8;
    
    const int dr[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    const int dc[8] = {0, 0, -1, 1, -1, 1, -1, 1};
    
    for(int i = 0; i < 8; i++){
        int newRow = row + dr[i];
        int newCol = col + dc[i];
        
        if(newRow < 0 || newCol < 0 || newRow >= 8 || newCol >= 8){
            continue;
        }
        
        int target = newRow * 8 + newCol;
        
        if(piece * board[target] > 0){
            continue;
        }
        
        moves.push_back({square, target});
    }
    addCastlingMoves(moves, square);

    return moves;
}

void addPawnMove(vector<Move>& moves, int from, int to){
    int piece = board[from];
    int promotionRow = piece > 0 ? 0 : 7;
    int destinationRow = to / 8;

    if(destinationRow == promotionRow){
        moves.push_back({from, to, WHITE_QUEEN});
        moves.push_back({from, to, WHITE_ROOK});
        moves.push_back({from, to, WHITE_BISHOP});
        moves.push_back({from, to, WHITE_KNIGHT});
    }
    else{
        moves.push_back({from, to});
    }
}

vector<Move> generatePawnMoves(int square){
    vector<Move> moves;
    
    if(square < 0 || square >= 64){
        return moves;
    }
    
    int piece = board[square];
    
    if(piece != WHITE_PAWN && piece != BLACK_PAWN){
        return moves;
    }
    
    int row = square / 8;
    int col = square % 8;
    
    int direction = (piece > 0) ? -1 : 1;
    int startRow = (piece > 0) ? 6 : 1;
    
    int enPassantRow = (piece > 0) ? 3 : 4;

    int newRow = row + direction;
    
    if(newRow < 0 || newRow >= 8){
        return moves;
    }
    
    // Single forward move
    int target = newRow * 8 + col;
    
    if(board[target] == EMPTY){
        addPawnMove(moves, square, target);
        
        // Double forward move
        if(row == startRow){
            int doubleRow = row + 2 * direction;
            int doubleTarget = doubleRow * 8 + col;
            
            if(board[doubleTarget] == EMPTY){
                addPawnMove(moves, square, doubleTarget);
            }
        }
    }
    
    // Diagonal captures
    const int dc[2] = {-1, 1};
    
    for(int i = 0; i < 2; i++){
        int newCol = col + dc[i];
        
        if(newCol < 0 || newCol >= 8){
            continue;
        }
        
        int captureTarget = newRow * 8 + newCol;
        
        if(piece * board[captureTarget] < 0){
            addPawnMove(moves, square, captureTarget);
        }

        else if(captureTarget == enPassantTarget &&
                board[captureTarget] == EMPTY &&
                row == enPassantRow &&
                (piece > 0) == whiteToMove){

                    int capturedSquare = row * 8 + newCol;
                
                if(board[capturedSquare] == -piece){
                    addPawnMove(moves, square, captureTarget);
                }
            }
    }
    
    return moves;
}

vector<Move> generatePieceMoves(int square){
    if(square < 0 || square >= 64){
        return {};
    }
    
    int piece = abs(board[square]);
    
    switch (piece)
    {
        case 1:
        return generatePawnMoves(square);
    case 2: 
    return generateKnightMoves(square);
    case 3:
    return generateBishopMoves(square);
    case 4:
    return generateRookMoves(square);
    case 5:
    return generateQueenMoves(square);
    case 6:
    return generateKingMoves(square);
    default:
    return {};
}
}

bool isPseudoLegalMoves(const Move& move){
    vector<Move> moves = generatePieceMoves(move.from);
    for(const Move& generatedMove : moves){
        if(generatedMove.from == move.from &&
            generatedMove.to == move.to &&
            generatedMove.promotion == move.promotion  ){
            return true;
        }
    }
    return false;
}

bool isInCheck(bool white){
    int king = white ? WHITE_KING : BLACK_KING;

    for(int i = 0; i < 64; i++){
        if(board[i] == king){
            return isSquareAttacked(i, !white);
        }   
    }
    return true;
}

vector<Move> generatePseudoLegalMoves(bool white){
    vector<Move> moves;
    int sign = white ? 1 : -1;

    for(int i = 0; i < 64; i++){
        int piece = board[i];
        if(piece == EMPTY){
            continue;
        }
        if((piece * sign) < 0){
            continue;
        }
        vector<Move> pieceMoves = generatePieceMoves(i);

        for(const Move& move : pieceMoves){
            if(abs(board[move.to]) == WHITE_KING){
                continue;
            }
            moves.push_back(move);
        }
    }

    return moves;
}

vector<Move> generateLegalMoves(bool white){
    vector<Move> legalMoves;
    vector<Move> pseudoLegalMoves = generatePseudoLegalMoves(white);

    for(const Move& move : pseudoLegalMoves){

        UndoState state = applyMove(move);

        bool safe = !isInCheck(white);

        undoMove(move, state);

        if(safe){
            legalMoves.push_back(move);
        }
    }

    return legalMoves;
}
