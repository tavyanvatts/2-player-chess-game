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

bool isLegal(vector<vector<char>> &board, int r1, int c1, int r2, int c2)
{
    int dr = r2 - r1;
    int dc = c2 - c1;
    if (board[r1][c1] == 'n' || board[r1][c1] == 'N')
    {
        if (abs(dr) * abs(dc) == 2)
            return true;
    }
    else if (board[r1][c1] == 'P' || board[r1][c1] == 'p')
    {
        int dir;
        if (board[r1][c1] == 'P')
            dir = -1;
        else
            dir = 1;
        if (dc == 0 && dr == dir && board[r2][c2] == '.')
            return true;
        else if (dc == 0 && dr == 2 * dir && r1 == (dir == -1 ? 6 : 1) && board[r1 + dir][c1] == '.' && board[r2][c2] == '.')
            return true;
        else if (abs(dc) == 1 && dr == dir && board[r2][c2] != '.')
            return true;
    }
    else return true;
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
        cout << endl;
    }
}