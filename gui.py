import os
import subprocess
import pygame

SIZE = 80  # pixels per square
SYMBOLS = {"k": "♚", "q": "♛", "r": "♜", "b": "♝", "n": "♞", "p": "♟"}

# start the C++ engine
exe = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                   "chess.exe" if os.name == "nt" else "chess")
engine = subprocess.Popen([exe, "--gui"], stdin=subprocess.PIPE,
                          stdout=subprocess.PIPE, text=True)


def read():
    return engine.stdout.readline().strip()


def read_position(first_line):
    board = [first_line] + [read() for _ in range(7)]
    return board, read()  # 8 rows, then whose turn / result


def name(row, col):
    return "abcdefgh"[col] + str(8 - row)


board, status = read_position(read())
selected = None

pygame.init()
screen = pygame.display.set_mode((SIZE * 8, SIZE * 8))
font = pygame.font.SysFont("segoeuisymbol,dejavusans", 58)
clock = pygame.time.Clock()


def draw():
    for r in range(8):
        for c in range(8):
            square = pygame.Rect(c * SIZE, r * SIZE, SIZE, SIZE)
            colour = (240, 217, 181) if (r + c) % 2 == 0 else (181, 136, 99)
            if selected == (r, c):
                colour = (130, 170, 90)
            pygame.draw.rect(screen, colour, square)
            piece = board[r][c]
            if piece != ".":
                main = (255, 255, 255) if piece.isupper() else (0, 0, 0)
                edge = (0, 0, 0) if piece.isupper() else (255, 255, 255)
                symbol = SYMBOLS[piece.lower()]
                outline = font.render(symbol, True, edge)
                for dx, dy in ((-2, 0), (2, 0), (0, -2), (0, 2)):
                    screen.blit(outline, outline.get_rect(center=(square.centerx + dx, square.centery + dy)))
                text = font.render(symbol, True, main)
                screen.blit(text, text.get_rect(center=square.center))
    turn = status in ("white", "black")
    pygame.display.set_caption(f"Chess - {status} to move" if turn else status)
    pygame.display.flip()


running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        elif event.type == pygame.MOUSEBUTTONDOWN and status in ("white", "black"):
            col, row = event.pos[0] // SIZE, event.pos[1] // SIZE
            if selected is None:
                if board[row][col] != ".":
                    selected = (row, col)
            else:
                engine.stdin.write(f"{name(*selected)} {name(row, col)}\n")
                engine.stdin.flush()
                reply = read()
                if reply != "invalid":
                    board, status = read_position(reply)
                selected = None
    draw()
    clock.tick(30)

engine.kill()
pygame.quit()