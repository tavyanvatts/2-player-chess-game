#include <bits/stdc++.h>
using namespace std;

char board[8][8];

void setupBoard(vector<vector<char>>& board) {
    string back = "rnbqkbnr";
    for (int c = 0; c < 8; c++) {
        board[0][c] = back[c];           // black pieces
        board[1][c] = 'p';
        for (int r = 2; r < 6; r++) board[r][c] = '.';
        board[6][c] = 'P';
        board[7][c] = toupper(back[c]);  // white pieces
    }
}

void printBoard(vector<vector<char>>& board) {
    for(int i = 0; i < 8; i++){
        cout << 8 - i << "  ";
        for(auto it : board[i]){
            cout << it << " ";
        }
        cout << endl;
    }
    
    cout << endl << "   a b c d e f g h" ;

}

int main() {
    vector<vector<char>> board(8, vector<char>(8));
    setupBoard(board);
    printBoard(board);
}