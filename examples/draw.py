# Draw a rectangle and some text with the engine
import sys

sys.path.insert(0, "../build")  # where the modules are built
import engine

window = engine.Window()
window.init(1280, 720, "Engine")
renderer = engine.Renderer()
renderer.init()
engine.set_current_renderer(renderer)
font = engine.Font()
font.init("../res/fonts/SourceCodePro-Regular.ttf", 128)

rect = engine.Rectangle((100, 100), (200, 120), (0.9, 0.3, 0.2, 1.0))
label = engine.Label(font, "Hello", (640, 360), (48, 48))

while not window.should_close():
    renderer.begin_batch()
    rect.draw()
    label.draw()
    renderer.end_batch()
    renderer.flush()
    window.swap_buffers()
    window.poll_events()

# Free OpenGL objects before the window
del label, rect, font
engine.set_current_renderer(None)
del renderer
del window
