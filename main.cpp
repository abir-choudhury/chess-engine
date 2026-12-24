#include <iostream>
#include <array>
#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

array<int, 64> board{};
bool whiteToMove = true;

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

array<int, 8> backRank = {WHITE_ROOK, WHITE_KNIGHT, WHITE_BISHOP, WHITE_QUEEN, WHITE_KING, WHITE_BISHOP, WHITE_KNIGHT, WHITE_ROOK};

void initBoard(){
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
};

Move parseMove(string input){
    Move move;
    if(input.length() != 4){
        return {-1, -1};
    }
    string src = input.substr(0, 2);
    string dest = input.substr(2, 2);
    move.from = sqrToIndex(src);
    move.to = sqrToIndex(dest);

    if(move.from == -1 || move.to == -1){
        return {-1, -1};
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
    return moves;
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
    
    int newRow = row + direction;
    
    if(newRow < 0 || newRow >= 8){
        return moves;
    }
    
    // Single forward move
    int target = newRow * 8 + col;
    
    if(board[target] == EMPTY){
        moves.push_back({square, target});
        
        // Double forward move
        if(row == startRow){
            int doubleRow = row + 2 * direction;
            int doubleTarget = doubleRow * 8 + col;
            
            if(board[doubleTarget] == EMPTY){
                moves.push_back({square, doubleTarget});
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
            moves.push_back({square, captureTarget});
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
        if(generatedMove.from == move.from && generatedMove.to == move.to){
            return true;
        }
    }
    return false;
}

bool isSquareAttacked(int square, bool byWhite){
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
        int newCol = col + dr[i];
        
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
        int piece = board[move.from];
        int captured = board[move.to];

        board[move.to] = piece;
        board[move.from] = EMPTY;

        bool safe = !isInCheck(white);

        board[move.from] = piece;
        board[move.to] = captured;

        if(safe){
            legalMoves.push_back(move);
        }
    }
    return legalMoves;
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

    board[move.to] = piece;
    board[move.from] = EMPTY;

    if(isInCheck(whiteToMove)){
        board[move.from] = piece;
        board[move.to] = target;

        cout << "ILLEGAL MOVE! King would be in check\n";

        return false;
    }

    whiteToMove = !whiteToMove;

    return true;
}

int main() {
    initBoard();
    printBoard();

    string input;

    while (true) {
        // NEW: Check for game-ending conditions
        bool inCheck = isInCheck(whiteToMove);
        vector<Move> legalMoves = generateLegalMoves(whiteToMove);

        if (legalMoves.empty()) {
            if (inCheck) {
                cout << "\nCHECKMATE! "
                     << (whiteToMove ? "Black" : "White")
                     << " wins!\n";
            }
            else {
                cout << "\nSTALEMATE! Game drawn.\n";
            }

            break;
        }

        cout << "\n" << (whiteToMove ? "White" : "Black")
             << " to move.\n";

        if (inCheck) {
            cout << "CHECK! Your king is under attack.\n";
        }

        cout << "Enter move: ";
        cin >> input;

        if (input == "exit")
            break;

        Move move = parseMove(input);

        if (makeMove(move))
            printBoard();
        else
            cout << "Invalid move!\n";
    }

    return 0;
}