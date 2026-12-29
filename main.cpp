#include <bits/stdc++.h>
using namespace std;

char board[8][8];

void setupBoard(vector<vector<char>> &board)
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

void printBoard(vector<vector<char>> &board)
{
    for (int i = 0; i < 8; i++)
    {
        cout << 8 - i << "  ";
        for (auto it : board[i])
        {
            cout << it << " ";
        }
        cout << endl;
    }

    cout << endl
         << "   a b c d e f g h";
}
bool valid(string from, string to, vector<vector<char>> &board)
{
    if (from == to)
        return false;
    if (from.size() != 2 || to.size() != 2)
        return false;
    if (from[1] - '0' > 8 || from[1] - '0' < 1)
        return false;
    if (from[0] - 'a' < 0 || from[0] - 'a' > 7)
        return false;
    if (to[1] - '0' > 8 || to[1] - '0' < 1)
        return false;
    if (to[0] - 'a' < 0 || to[0] - 'a' > 7)
        return false;
    if (board[8 - (from[1] - '0')][from[0] - 'a'] == '.')
        return false;
    return true;
}

bool pathclear(vector<vector<char>> &board, int r1, int c1, int r2, int c2)
{
    int stepR = (r2 > r1) - (r2 < r1);
    int stepC = (c2 > c1) - (c2 < c1);
    r1 += stepR; // move off the start square
    c1 += stepC;
    while (r1 != r2 || c1 != c2)
    { // stop on reaching the target
        if (board[r1][c1] != '.')
            return false;
        r1 += stepR;
        c1 += stepC;
    }
    return true;
}

bool isLegal(vector<vector<char>> &board, int r1, int c1, int r2, int c2)
{
    int dr = r2 - r1;
    int dc = c2 - c1;
    char piece = tolower(board[r1][c1]);
    bool straight = dr == 0 || dc == 0;
    bool diagonal = abs(dr) == abs(dc);

    if (piece == 'n')
        return abs(dr) * abs(dc) == 2;
    if (piece == 'k')
        return abs(dr) <= 1 && abs(dc) <= 1;
    if (piece == 'r')
        return straight && pathclear(board, r1, c1, r2, c2);
    if (piece == 'b')
        return diagonal && pathclear(board, r1, c1, r2, c2);
    if (piece == 'q')
        return (straight || diagonal) && pathclear(board, r1, c1, r2, c2);
    if (piece == 'p')
    {
        int dir = board[r1][c1] == 'P' ? -1 : 1;
        if (dc == 0 && dr == dir)
            return board[r2][c2] == '.';
        if (dc == 0 && dr == 2 * dir)
            return r1 == (dir == -1 ? 6 : 1) && board[r1 + dir][c1] == '.' && board[r2][c2] == '.';
        return abs(dc) == 1 && dr == dir && board[r2][c2] != '.';
    }
    return false;
}
bool inCheck(vector<vector<char>> &board, bool white)
{
    char king = white ? 'K' : 'k';
    int kr = -1, kc = -1;

    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (board[r][c] == king)
            {
                kr = r;
                kc = c;
            }
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
        {
            char p = board[r][c];
            bool enemy = white ? islower(p) : isupper(p);
            if (enemy && isLegal(board, r, c, kr, kc))
                return true;
        }

    return false;
}
bool hasAnyMove(vector<vector<char>> &board, bool white)
{
    for (int r1 = 0; r1 < 8; r1++)
        for (int c1 = 0; c1 < 8; c1++)
        {
            char piece = board[r1][c1];
            if (!(white ? isupper(piece) : islower(piece)))
                continue;

            for (int r2 = 0; r2 < 8; r2++)
                for (int c2 = 0; c2 < 8; c2++)
                {
                    char target = board[r2][c2];
                    if (white ? isupper(target) : islower(target))
                        continue;
                    if (!isLegal(board, r1, c1, r2, c2))
                        continue;

                    board[r2][c2] = piece; // try
                    board[r1][c1] = '.';
                    bool safe = !inCheck(board, white);
                    board[r1][c1] = piece; // undo
                    board[r2][c2] = target;

                    if (safe)
                        return true;
                }
        }
    return false;
}
int main()
{
    vector<vector<char>> board(8, vector<char>(8));
    setupBoard(board);
    printBoard(board);
    cout << endl;
    string from, to;
    bool whiteTurn = true;
    while (cin >> from && from != "quit" && cin >> to)
    {
        if (!valid(from, to, board))
        {
            cout << "Invalid Move" << endl;
            continue;
        }
        int row1 = 8 - (from[1] - '0');
        int row2 = 8 - (to[1] - '0');
        int col1 = from[0] - 'a';
        int col2 = to[0] - 'a';
        char piece = board[row1][col1];
        char target = board[row2][col2];
        bool ownPiece = whiteTurn ? isupper(piece) : islower(piece);
        bool ownTarget = whiteTurn ? isupper(target) : islower(target);
        if (!ownPiece || ownTarget || !isLegal(board, row1, col1, row2, col2))
        {
            cout << "Invalid Move" << endl;
            continue;
        }
        board[row2][col2] = board[row1][col1];
        board[row1][col1] = '.';
        whiteTurn = !whiteTurn;
        printBoard(board);
        if (!hasAnyMove(board, whiteTurn))
        {
            if (inCheck(board, whiteTurn))
                cout << "Checkmate! " << (whiteTurn ? "Black" : "White") << " wins" << endl;
            else
                cout << "Stalemate! It's a draw" << endl;
            break;
        }
        cout << endl;
    }
}