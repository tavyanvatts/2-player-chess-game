#include <bits/stdc++.h>
using namespace std;

using Board = vector<vector<char>>;

void setupBoard(Board &board)
{
    string back = "rnbqkbnr";
    for (int c = 0; c < 8; c++)
    {
        board[0][c] = back[c]; // black pieces
        board[1][c] = 'p';
        for (int r = 2; r < 6; r++)
            board[r][c] = '.';
        board[6][c] = 'P';
        board[7][c] = toupper(back[c]); // white pieces
    }
}

void printBoard(const Board &board, bool plain)
{
    for (int r = 0; r < 8; r++)
    {
        if (!plain) cout << 8 - r << "  ";
        for (char p : board[r])
        {
            cout << p;
            if (!plain) cout << ' ';
        }
        cout << endl;
    }
    if (!plain) cout << "\n   a b c d e f g h" << endl;
}

bool pathclear(const Board &board, int r1, int c1, int r2, int c2)
{
    int stepR = (r2 > r1) - (r2 < r1);
    int stepC = (c2 > c1) - (c2 < c1);
    for (int r = r1 + stepR, c = c1 + stepC; r != r2 || c != c2; r += stepR, c += stepC)
        if (board[r][c] != '.') return false;
    return true;
}

bool isLegal(const Board &board, int r1, int c1, int r2, int c2)
{
    int dr = r2 - r1, dc = c2 - c1;
    char piece = tolower(board[r1][c1]);
    bool straight = dr == 0 || dc == 0;
    bool diagonal = abs(dr) == abs(dc);

    if (piece == 'n') return abs(dr) * abs(dc) == 2;
    if (piece == 'k') return abs(dr) <= 1 && abs(dc) <= 1;
    if (piece == 'r') return straight && pathclear(board, r1, c1, r2, c2);
    if (piece == 'b') return diagonal && pathclear(board, r1, c1, r2, c2);
    if (piece == 'q') return (straight || diagonal) && pathclear(board, r1, c1, r2, c2);
    if (piece == 'p')
    {
        int dir = board[r1][c1] == 'P' ? -1 : 1;
        if (dc == 0 && dr == dir) return board[r2][c2] == '.';
        if (dc == 0 && dr == 2 * dir)
            return r1 == (dir == -1 ? 6 : 1) && board[r1 + dir][c1] == '.' && board[r2][c2] == '.';
        return abs(dc) == 1 && dr == dir && board[r2][c2] != '.';
    }
    return false;
}

bool isOwn(char p, bool white) { return white ? isupper(p) : islower(p); }

bool inCheck(const Board &board, bool white)
{
    char king = white ? 'K' : 'k';
    int kr = -1, kc = -1;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (board[r][c] == king) { kr = r; kc = c; }

    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (isOwn(board[r][c], !white) && isLegal(board, r, c, kr, kc))
                return true;
    return false;
}

// is this a full legal move for this side?
bool canMove(Board &board, bool white, int r1, int c1, int r2, int c2)
{
    char piece = board[r1][c1], target = board[r2][c2];
    if (!isOwn(piece, white) || isOwn(target, white) || !isLegal(board, r1, c1, r2, c2))
        return false;
    board[r2][c2] = piece; // try
    board[r1][c1] = '.';
    bool safe = !inCheck(board, white);
    board[r1][c1] = piece; // undo
    board[r2][c2] = target;
    return safe;
}

bool hasAnyMove(Board &board, bool white)
{
    for (int a = 0; a < 64; a++)
        for (int b = 0; b < 64; b++)
            if (canMove(board, white, a / 8, a % 8, b / 8, b % 8))
                return true;
    return false;
}

bool isSquare(const string &s)
{
    return s.size() == 2 && s[0] >= 'a' && s[0] <= 'h' && s[1] >= '1' && s[1] <= '8';
}

int main(int argc, char *argv[])
{
    bool plain = argc > 1 && string(argv[1]) == "--gui"; // used by gui.py
    Board board(8, vector<char>(8));
    setupBoard(board);
    printBoard(board, plain);
    cout << "white" << endl;

    bool whiteTurn = true;
    string from, to;
    while (cin >> from && from != "quit" && cin >> to)
    {
        bool ok = isSquare(from) && isSquare(to);
        int r1 = 0, c1 = 0, r2 = 0, c2 = 0;
        if (ok)
        {
            r1 = 8 - (from[1] - '0'); c1 = from[0] - 'a';
            r2 = 8 - (to[1] - '0');   c2 = to[0] - 'a';
            ok = canMove(board, whiteTurn, r1, c1, r2, c2);
        }
        if (!ok)
        {
            cout << "invalid" << endl;
            continue;
        }

        board[r2][c2] = board[r1][c1];
        board[r1][c1] = '.';
        if (board[r2][c2] == 'P' && r2 == 0) board[r2][c2] = 'Q'; // promotion
        if (board[r2][c2] == 'p' && r2 == 7) board[r2][c2] = 'q';
        whiteTurn = !whiteTurn;

        printBoard(board, plain);
        string side = whiteTurn ? "white" : "black";
        if (!hasAnyMove(board, whiteTurn))
        {
            if (inCheck(board, whiteTurn))
                cout << "Checkmate! " << (whiteTurn ? "Black" : "White") << " wins" << endl;
            else
                cout << "Stalemate! It's a draw" << endl;
            break;
        }
        cout << side << endl;
    }
}
