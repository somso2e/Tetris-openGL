# Run the game logic without a window
import sys

sys.path.insert(0, "../build")  # where the modules are built
import tetris

logic = tetris.Logic()
logic.game_mode = tetris.Logic.GameMode.CLASSIC
logic.reset()

for _ in range(5):
    logic.input(tetris.Logic.Action.HARD_DROP)
    logic.update(1 / 60)

print("score:", logic.score)
print("active:", logic.active_tetromino)
print("next:", [t.type.name for t in logic.next_tetrominoes])
print(logic.boolmap.T.astype(int))
