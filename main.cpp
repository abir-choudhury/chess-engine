#include <iostream>
#include <array>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstdint>
#include <chrono>
#include <sstream>
#include <algorithm>
#include <random>
#include <unordered_map>

using namespace std;

array<int, 64> board{};

bool whiteKingSideCastle = true;
bool whiteQueenSideCastle = true;
bool blackKingSideCastle = true;
bool blackQueenSideCastle = true;
bool whiteToMove = true;

int enPassantTarget = -1;

int halfmoveClock = 0;
int fullmoveNumber = 1;

uint64_t zobristPieces[12][64]{};
uint64_t zobristCastling[16]{};
uint64_t zobristEnPassant[8]{};
uint64_t zobristSideToMove = 0;

unordered_map<uint64_t, int> positionHistory;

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

array<int, 8> backRank = {WHITE_ROOK, WHITE_KNIGHT, WHITE_BISHOP, WHITE_QUEEN, WHITE_KING, WHITE_BISHOP, WHITE_KNIGHT, WHITE_ROOK};

void initZobrist(){
    mt19937_64 rng(123456789);
    
    for(int piece = 0; piece < 12; piece++){
        for(int square = 0; square < 64; square++){
            zobristPieces[piece][square] = rng();
        }
    }
    
    for(int i = 0; i < 16; i++){
        zobristCastling[i] = rng();
    }
    
    for(int i = 0; i < 8; i++){
        zobristEnPassant[i] = rng();
    }
    
    zobristSideToMove = rng();
}

int pieceToZobristIndex(int piece){
    if(piece == EMPTY || abs(piece) > 6){
        return -1;
    }

    if(piece > 0){
        return piece - 1;
    }
    else{
        return abs(piece) + 5;
    }
}

int getCastlingMask(){
    int mask = 0;

    if(whiteKingSideCastle){
        mask |= 1;
    }
    if(whiteQueenSideCastle){
        mask |= 2;
    }
    if(blackKingSideCastle){
        mask |= 4;
    }
    if(blackQueenSideCastle){
        mask |= 8;
    }

    return mask;
}

void initBoard(){
    whiteToMove = true;

    whiteKingSideCastle = true;
    whiteQueenSideCastle = true;
    blackKingSideCastle = true;
    blackQueenSideCastle = true;

    enPassantTarget = -1;

    halfmoveClock = 0;
    fullmoveNumber = 1;

    board.fill(EMPTY);

    for(int i = 8; i < 16; i++){
        board[i] = BLACK_PAWN;
    }

    for(int i = 48; i < 56; i++){
        board[i] = WHITE_PAWN;
    }

    for(int i = 0; i < 8; i++){
        board[i] = -backRank[i];
        board[56 + i] = backRank[i];
    }
}

char pieceToChar(int piece){
    switch(piece){
        case WHITE_PAWN:
        return 'P';
        case BLACK_PAWN:
        return 'p';
        case WHITE_BISHOP:
        return 'B';
        case WHITE_KING:
        return 'K';
        case WHITE_KNIGHT:
        return 'N';
        case WHITE_QUEEN:
        return 'Q';
        case WHITE_ROOK:
        return 'R';
        case BLACK_BISHOP:
        return 'b';
        case BLACK_KING:
        return 'k';
        case BLACK_KNIGHT:
        return 'n';
        case BLACK_QUEEN:
        return 'q';
        case BLACK_ROOK:
        return 'r';
        default:
        return '-';
    }
}

int charToPiece(char c){
    switch(c){
        case 'P': return WHITE_PAWN;
        case 'N': return WHITE_KNIGHT;
        case 'B': return WHITE_BISHOP;
        case 'R': return WHITE_ROOK;
        case 'Q': return WHITE_QUEEN;
        case 'K': return WHITE_KING;

        case 'p': return BLACK_PAWN;
        case 'n': return BLACK_KNIGHT;
        case 'b': return BLACK_BISHOP;
        case 'r': return BLACK_ROOK;
        case 'q': return BLACK_QUEEN;
        case 'k': return BLACK_KING;

        default: return EMPTY;
    }
}

void printBoard(){
    for(int i = 0; i < 64; i++){
        if((i) % 8 == 0){
            cout << '\n' << 8 - i / 8 << " ";
        }
        cout << pieceToChar(board[i]) <<  " ";
    }

    cout << "\n  ";

    for(int i = 0; i < 8; i++){
        cout << char('a' + i) << " ";
    }

    cout << '\n';
}

int sqrToIndex(string square){
    if(square.length() != 2){
        return -1;
    }

    if(square[0] < 'a' || square[0] > 'h' ||
       square[1] < '1' || square[1] > '8'){
        return -1;
    }

    int col = square[0] - 'a';
    int rank = square[1] - '0';
    int row = 8 - rank;

    int index = row * 8 + col;

    return index;
}

string indexToSqr(int index){
    if(index < 0 || index >= 64){
        return "";
    }

    int row = index / 8;
    int col = index % 8;

    char file = 'a' + col;
    char rank = '0' + (8 - row);

    string square = "";
    square += file;
    square += rank;

    return square;
}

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

Move parseMove(string input){
    Move move;
    if(input.length() != 4 && input.length() != 5){
        return {-1, -1};
    }
    string src = input.substr(0, 2);
    string dest = input.substr(2, 2);

    move.from = sqrToIndex(src);
    move.to = sqrToIndex(dest);

    if(move.from == -1 || move.to == -1){
        return {-1, -1};
    }

    if(input.length() == 5){
        switch (input[4])
        {
        case 'q':
            move.promotion = WHITE_QUEEN;
            break;
        case 'r':
            move.promotion = WHITE_ROOK;
            break;
        case 'b':
            move.promotion = WHITE_BISHOP;
            break;
        case 'n':
            move.promotion = WHITE_KNIGHT;
            break;
        default:
            return {-1, -1};
        }
    }

    return move;
}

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

void updateCastlingRights(const Move& move, int piece, int captured){
    if(piece == WHITE_KING){
        whiteKingSideCastle = false;
        whiteQueenSideCastle = false;
    }
    
    if(piece == BLACK_KING){
        blackKingSideCastle = false;
        blackQueenSideCastle = false;
    }
    
    if(piece == WHITE_ROOK){
        if(move.from == 63){
            whiteKingSideCastle = false;
        }
        if(move.from == 56){
            whiteQueenSideCastle = false;
        }
    }
    
    if(piece == BLACK_ROOK){
        if(move.from == 7){
            blackKingSideCastle = false;
        }
        if(move.from == 0){
            blackQueenSideCastle = false;
        }
    }
    
    if(captured == WHITE_ROOK){
        if(move.to == 63){
            whiteKingSideCastle = false;
        }
        if(move.to == 56){
            whiteQueenSideCastle = false;
        }
    }

    if(captured == BLACK_ROOK){
        if(move.to == 7){
            blackKingSideCastle = false;
        }
        if(move.to == 0){
            blackQueenSideCastle = false;
        }
    }
}

UndoState applyMove(const Move& move){
    UndoState state;

    state.movedPiece = board[move.from];
    state.capturedPiece = board[move.to];
    
    state.whiteKingSideCastle = whiteKingSideCastle;
    state.whiteQueenSideCastle = whiteQueenSideCastle;
    state.blackKingSideCastle = blackKingSideCastle;
    state.blackQueenSideCastle = blackQueenSideCastle;
    
    state.whiteToMove = whiteToMove;
    
    state.enPassantTarget = enPassantTarget;
    state.capturedSquare = move.to;

    state.halfmoveClock = halfmoveClock;
    state.fullmoveNumber = fullmoveNumber;

    int piece = state.movedPiece;
    
    if(abs(piece) == WHITE_PAWN &&
       move.to == enPassantTarget &&
       board[move.to] == EMPTY &&
       move.from % 8 != move.to % 8){

        int direction = (piece > 0) ? -1 : 1;

        state.capturedSquare = move.to - direction * 8;
        state.capturedPiece = board[state.capturedSquare];

        board[state.capturedSquare] = EMPTY;
    }

    if(move.promotion != EMPTY){
        int sign = (piece > 0) ? 1 : -1;
        board[move.to] = sign * move.promotion;
    }
    else{
        board[move.to] = piece;
    }
    board[move.from] = EMPTY;
    
    if(abs(piece) == WHITE_KING && abs(move.to - move.from) == 2){
        int rookFrom;
        int rookTo;
        
        if(move.to > move.from){
            rookFrom = move.from + 3;
            rookTo = move.from + 1;
        }
        else{
            rookFrom = move.from - 4;
            rookTo = move.from - 1; 
        }
        board[rookTo] = board[rookFrom];
        board[rookFrom] = EMPTY;
    }
    
    enPassantTarget = -1;

    if(abs(piece) == WHITE_PAWN &&
       abs(move.to - move.from) == 16){

        enPassantTarget = (move.from + move.to) / 2;
    }

    updateCastlingRights(move, piece, state.capturedPiece);
    
    if(abs(piece) == WHITE_PAWN || state.capturedPiece != EMPTY){
        halfmoveClock = 0;
    }
    else{
        halfmoveClock += 1;
    }

    if(!whiteToMove){
        fullmoveNumber += 1;
    }

    whiteToMove = !whiteToMove;
    
    return state;
}

void undoMove(const Move& move, const UndoState& state){
    int piece = state.movedPiece;
    
    board[move.from] = state.movedPiece;
    board[move.to] = EMPTY;
    board[state.capturedSquare] = state.capturedPiece; 
    
    if(abs(piece) == WHITE_KING && abs(move.to - move.from) == 2){
        int rookFrom;
        int rookTo;
        
        if(move.to > move.from){
            rookFrom = move.from + 3;
            rookTo = move.from + 1;
        }
        else{
            rookFrom = move.from - 4;
            rookTo = move.from - 1;
        }
        
        board[rookFrom] = board[rookTo];
        board[rookTo] = EMPTY;
    }
    
    whiteKingSideCastle = state.whiteKingSideCastle;
    whiteQueenSideCastle = state.whiteQueenSideCastle;
    blackKingSideCastle = state.blackKingSideCastle;
    blackQueenSideCastle = state.blackQueenSideCastle;
    
    enPassantTarget = state.enPassantTarget;

    whiteToMove = state.whiteToMove;

    halfmoveClock = state.halfmoveClock;
    fullmoveNumber = state.fullmoveNumber;
    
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

bool hasLegalEnPassant(){
    if(enPassantTarget == -1){
        return false;
    }
    vector<Move> moves = generateLegalMoves(whiteToMove);

    for(const Move& move : moves){
        if(abs(board[move.from]) == WHITE_PAWN 
        && move.to == enPassantTarget
        && board[move.to] == EMPTY
        && move.from % 8 != move.to % 8){
            return true;
        }
    }
    
    return false;
}

uint64_t computeZobristHash(){
    uint64_t hash = 0;

    for(int i = 0; i < 64; i++){
        if(board[i] == EMPTY){
            continue;
        }
        int index = pieceToZobristIndex(board[i]);
        hash ^= zobristPieces[index][i]; 
    }
    int mask = getCastlingMask();
    hash ^= zobristCastling[mask];

    if(!whiteToMove){
        hash ^= zobristSideToMove;
    }
    if(hasLegalEnPassant()){
        int file = enPassantTarget % 8;
        hash ^= zobristEnPassant[file];
    }

    return hash;
}

void recordPosition(){
    uint64_t hash = computeZobristHash();
    positionHistory[hash]++;
}

void resetPositionHistory(){
    positionHistory.clear();
    recordPosition();
}

bool canClaimThreefoldDraw(){
    uint64_t hash = computeZobristHash();
    auto it = positionHistory.find(hash);

    return it != positionHistory.end() && it->second >= 3;
}

bool isFivefoldRepetitionDraw(){
    uint64_t hash = computeZobristHash();
    auto it = positionHistory.find(hash);

    return it != positionHistory.end() && it->second >=5;
}

bool makeMove(const Move& move){

    if(move.from < 0 || move.from >= 64 ||
       move.to < 0 || move.to >= 64){
        return false;
    }

    if(move.from == move.to){
        return false;
    }

    int piece = board[move.from];
    int target = board[move.to];

    if(piece == EMPTY){
        return false;
    }

    if(whiteToMove && piece < 0){
        return false;
    }

    if(!whiteToMove && piece > 0){
        return false;
    }

    if(piece * target > 0){
        return false;
    }

    if(abs(target) == WHITE_KING){
        return false;
    }

    if(!isPseudoLegalMoves(move)){
        return false;
    }

    UndoState state = applyMove(move);

    if(isInCheck(state.whiteToMove)){
        undoMove(move, state);

        cout << "ILLEGAL MOVE! King would be in check\n";

        return false;
    }
    recordPosition();
    return true;
}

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

bool loadFen(const string& fen){
    stringstream ss(fen);

    string placement, activeColor, castling, enPassant;
    int halfMove, fullMove;
    bool tempWhiteToMove;

    bool tempWK = false;
    bool tempWQ = false;
    bool tempBK = false;
    bool tempBQ = false;

    int tempEnPassant = -1;

    // Extract the six FEN fields
    if(!(ss >> placement >> activeColor >> castling
            >> enPassant >> halfMove >> fullMove)){
        return false;
    }

    // Reject additional fields
    string extra;
    if(ss >> extra){
        return false;
    }

    // 1. Piece placement
    array<int, 64> tempBoard{};

    int rank = 0;
    int file = 0;

    for(char c : placement){
        if(c == '/'){
            if(file != 8 || rank >= 7){
                return false;
            }

            rank++;
            file = 0;
        }
        else if(c >= '1' && c <= '8'){
            file += c - '0';

            if(file > 8){
                return false;
            }
        }
        else{
            int piece = charToPiece(c);

            if(piece == EMPTY || file >= 8){
                return false;
            }

            tempBoard[rank * 8 + file] = piece;
            file++;
        }
    }

    if(rank != 7 || file != 8){
        return false;
    }

    // Validate kings
    if(count(tempBoard.begin(), tempBoard.end(), WHITE_KING) != 1 ||
       count(tempBoard.begin(), tempBoard.end(), BLACK_KING) != 1){
        return false;
    }

    // Reject pawns on promotion ranks
    for(int i = 0; i < 8; i++){
        if(abs(tempBoard[i]) == WHITE_PAWN ||
           abs(tempBoard[56 + i]) == WHITE_PAWN){
            return false;
        }
    }

    // 2. Active colour
    if(activeColor == "w"){
        tempWhiteToMove = true;
    }
    else if(activeColor == "b"){
        tempWhiteToMove = false;
    }
    else{
        return false;
    }

    // 3. Castling rights
    if(castling != "-"){
        for(char c : castling){
            switch(c){
                case 'K':
                    if(tempWK) return false;
                    tempWK = true;
                    break;

                case 'Q':
                    if(tempWQ) return false;
                    tempWQ = true;
                    break;

                case 'k':
                    if(tempBK) return false;
                    tempBK = true;
                    break;

                case 'q':
                    if(tempBQ) return false;
                    tempBQ = true;
                    break;

                default:
                    return false;
            }
        }
    }

    // Validate king and rook positions
    if(tempWK && (tempBoard[60] != WHITE_KING ||
                  tempBoard[63] != WHITE_ROOK)){
        return false;
    }

    if(tempWQ && (tempBoard[60] != WHITE_KING ||
                  tempBoard[56] != WHITE_ROOK)){
        return false;
    }

    if(tempBK && (tempBoard[4] != BLACK_KING ||
                  tempBoard[7] != BLACK_ROOK)){
        return false;
    }

    if(tempBQ && (tempBoard[4] != BLACK_KING ||
                  tempBoard[0] != BLACK_ROOK)){
        return false;
    }

    // 4. En passant target
    if(enPassant != "-"){
        tempEnPassant = sqrToIndex(enPassant);

        if(tempEnPassant == -1){
            return false;
        }

        int expectedRow = tempWhiteToMove ? 2 : 5;

        if(tempEnPassant / 8 != expectedRow){
            return false;
        }

        if(tempBoard[tempEnPassant] != EMPTY){
            return false;
        }

        int pawnSquare = tempWhiteToMove
                       ? tempEnPassant + 8
                       : tempEnPassant - 8;

        int expectedPawn = tempWhiteToMove
                         ? BLACK_PAWN
                         : WHITE_PAWN;

        if(tempBoard[pawnSquare] != expectedPawn){
            return false;
        }

        int originSquare = tempWhiteToMove
                         ? tempEnPassant - 8
                         : tempEnPassant + 8;

        if(tempBoard[originSquare] != EMPTY){
            return false;
        }
    }

    // 5 and 6. Move counters
    if(halfMove < 0 || fullMove < 1){
        return false;
    }

    // All validation passed.
    // Update the actual game state.
    board = tempBoard;

    whiteToMove = tempWhiteToMove;

    whiteKingSideCastle = tempWK;
    whiteQueenSideCastle = tempWQ;
    blackKingSideCastle = tempBK;
    blackQueenSideCastle = tempBQ;

    enPassantTarget = tempEnPassant;

    halfmoveClock = halfMove;
    fullmoveNumber = fullMove;

    resetPositionHistory();
    return true;
}

bool canClaimFiftyMoveDraw(){
    return halfmoveClock >= 100;
}

bool isSeventyFiveMoveDraw(){
    return halfmoveClock >= 150;
}

bool isInsufficientMaterial(){
    int knights = 0;
    int bishops = 0;
    int lightBishops = 0;
    int darkBishops = 0;

    for(int i = 0; i < 64; i++){
        int piece = abs(board[i]);

        if(piece == EMPTY || piece == WHITE_KING){
            continue;
        }

        if(piece == WHITE_PAWN ||
           piece == WHITE_ROOK ||
           piece == WHITE_QUEEN){
            return false;
        }

        if(piece == WHITE_KNIGHT){
            knights++;
        }

        if(piece == WHITE_BISHOP){
            bishops++;

            int row = i / 8;
            int col = i % 8;

            if((row + col) % 2 == 0){
                lightBishops++;
            }
            else{
                darkBishops++;
            }
        }
    }

    // King vs King, King + Knight, or King + Bishop
    if(knights + bishops <= 1){
        return true;
    }

    // All remaining bishops occupy the same square colour
    if(knights == 0 && 
       (lightBishops == 0 || darkBishops == 0)){
        return true;
    }

    return false;
}

GameResult getGameResult(){
    vector<Move> moves = generateLegalMoves(whiteToMove);
    
    if(moves.empty()){
        if(isInCheck(whiteToMove)){
            if(whiteToMove){
                return BLACK_WINS;
            }
            else{
                return WHITE_WINS;
            }
        }

        return DRAW_STALEMATE;
    }
    if(isInsufficientMaterial()){
        return DRAW_INSUFFICIENT_MATERIAL;
    }
    if(isSeventyFiveMoveDraw()){
        return DRAW_SEVENTY_FIVE_MOVE;
    }
    if(isFivefoldRepetitionDraw()){
        return DRAW_FIVEFOLD_REPETITION;
    }

    return ONGOING;
}

void printGameResult(GameResult result){
    switch(result){
        case WHITE_WINS:
            cout << "\nCHECKMATE! White wins!\n";
            break;

        case BLACK_WINS:
            cout << "\nCHECKMATE! Black wins!\n";
            break;

        case DRAW_STALEMATE:
            cout << "\nDRAW! Stalemate.\n";
            break;

        case DRAW_INSUFFICIENT_MATERIAL:
            cout << "\nDRAW! Insufficient material.\n";
            break;

        case DRAW_SEVENTY_FIVE_MOVE:
            cout << "\nDRAW! Seventy-five-move rule.\n";
            break;

        case DRAW_FIVEFOLD_REPETITION:
            cout << "\nDRAW! Fivefold repetition.\n";
            break;

        case DRAW_FIFTY_MOVE:
            cout << "\nDRAW! Fifty-move rule claimed.\n";
            break;

        case DRAW_THREEFOLD_REPETITION:
            cout << "\nDRAW! Threefold repetition claimed.\n";
            break;

        case ONGOING:
            return;
    }
}

int main(){
    initZobrist();
    initBoard();
    resetPositionHistory();
    printBoard();

    string input;

    while(true){

        // Game result detection
        GameResult result = getGameResult();

        if(result != ONGOING){
            printGameResult(result);
            break;
        }

        // Current position information
        bool inCheck = isInCheck(whiteToMove);
        vector<Move> legalMoves = generateLegalMoves(whiteToMove);

        cout << "\n" << (whiteToMove ? "White" : "Black")
             << " to move.\n";

        cout << "Available legal moves: "
             << legalMoves.size() << '\n';

        if(inCheck){
            cout << "CHECK! Your king is under attack.\n";
        }

        // Draw claim availability
        if(canClaimFiftyMoveDraw()){
            cout << "Fifty-move draw available. Type 'claim'.\n";
        }

        if(canClaimThreefoldDraw()){
            cout << "Threefold repetition draw available. Type 'claim'.\n";
        }

        // Input
        cout << "Enter move: ";

        if(!(cin >> input)){
            break;
        }

        // Exit command
        if(input == "exit"){
            break;
        }

        // Perft benchmark
        if(input == "perft"){
            int depth;

            if(!(cin >> depth)){
                break;
            }

            if(depth < 0){
                cout << "Invalid depth!\n";
                continue;
            }

            benchmarkPerft(depth);
            continue;
        }

        // Perft divide
        if(input == "divide"){
            int depth;

            if(!(cin >> depth)){
                break;
            }

            if(depth <= 0){
                cout << "Invalid depth!\n";
                continue;
            }

            perftDivide(depth);
            continue;
        }

        // FEN loader
        if(input == "fen"){
            string fen;
            getline(cin >> ws, fen);

            if(loadFen(fen)){
                cout << "FEN loaded successfully!\n";
                printBoard();
            }
            else{
                cout << "Invalid FEN!\n";
            }

            continue;
        }

        // Draw claim
        if(input == "claim"){

            if(canClaimFiftyMoveDraw()){
                printGameResult(DRAW_FIFTY_MOVE);
                break;
            }

            if(canClaimThreefoldDraw()){
                printGameResult(DRAW_THREEFOLD_REPETITION);
                break;
            }

            cout << "No valid draw claim available!\n";
            continue;
        }

        // Normal move handling
        Move move = parseMove(input);

        if(makeMove(move)){
            printBoard();
        }
        else{
            cout << "Invalid move!\n";
        }
    }

    return 0;
}