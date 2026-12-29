#include "board.h"
#include "zobrist.h"
#include <array>
#include <string>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cstdlib>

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

array<int, 8> backRank = {WHITE_ROOK, WHITE_KNIGHT, WHITE_BISHOP, WHITE_QUEEN, WHITE_KING, WHITE_BISHOP, WHITE_KNIGHT, WHITE_ROOK};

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
