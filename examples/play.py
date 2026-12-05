# Play Tetris, with Python running the loop
import sys
sys.path.insert(0, "../build")  # where the modules are built
import tetris

game = tetris.Tetris()
game.start()

while game.step():
    pass

print("score:", game.logic.score, "lines:", game.logic.lines_cleared)
