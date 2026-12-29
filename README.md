# Chess in C++
 
A two-player chess game. The rules are written from scratch in C++, and a small Python (pygame) window draws the board.

![Screenshot](sample.png)
 
## Features
 
- Legal movement for all six pieces
- Moves that leave your own king in check are rejected
- Checkmate and stalemate detection
- Pawn promotion (always to a queen)
- Click-to-move window, or play in the terminal
 
## How it works
 
- `main.cpp` stores the board as an 8×8 grid, validates each move and detects the end of the game. To test a move, it plays it, checks whether the king is attacked, then undoes it.
- `gui.py` starts the compiled C++ program, sends it moves such as `e2 e4`, and draws the board it sends back.
 
## Requirements
 
- A C++17 compiler (g++)
- Python 3 with pygame
 
## Run
 
```bash
pip install pygame
g++ -std=c++17 -Wall main.cpp -o chess
python gui.py
```
 
Click a piece, then click its destination. The window title shows whose turn it is.
 
To play in the terminal instead, run `./chess` (Windows PowerShell: `.\chess`) and type moves like `e2 e4`. Type `quit` to exit.
 
## Not yet supported
 
- Castling and en passant
- Draws by repetition, the 50-move rule or insufficient material
- Choosing the promotion piece
 
## Planned
 
- A computer opponent using piece values, minimax and alpha-beta pruning
 
