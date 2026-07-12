import os
import sys
import unittest

# Add the build directory to the path to import the Tetris module
sys.path.append(os.path.join(os.path.dirname(__file__), '..', 'build'))

import Tetris

class TestTetrisLogicHeadless(unittest.TestCase):
    """Test the core TetrisLogic class in a headless environment."""

    def setUp(self):
        """Initialize a new headless game for each test."""
        self.logic = Tetris.Tetris()
        self.logic.start()

    def test_initial_state(self):
        """Verify the game starts with correct initial values."""
        self.assertFalse(self.logic.is_game_over)
        self.assertFalse(self.logic.done)
        self.assertEqual(self.logic.score, 0)
        self.assertEqual(self.logic.total_lines_cleared, 0)
        
        # Maps should be properly initialized
        display_map = self.logic.display_map
        self.assertIsNotNone(display_map)
        
        # Check active tetromino
        active = self.logic.active_tetromino
        self.assertIsNotNone(active)
        self.assertIn(active.t, [
            Tetris.TetrominoType.I, Tetris.TetrominoType.O,
            Tetris.TetrominoType.J, Tetris.TetrominoType.L,
            Tetris.TetrominoType.T, Tetris.TetrominoType.S,
            Tetris.TetrominoType.Z
        ])

    def test_process_input(self):
        """Verify that processing inputs doesn't crash."""
        self.logic.process_input(Tetris.Tetris.movement.right)
        self.logic.process_input(Tetris.Tetris.movement.left)
        self.logic.process_input(Tetris.Tetris.movement.down)
        self.logic.process_input(Tetris.Tetris.movement.rotateR)
        self.logic.process_input(Tetris.Tetris.movement.rotateL)
        self.logic.process_input(Tetris.Tetris.movement.rotate2)
        self.logic.process_input(Tetris.Tetris.movement.swap)
        self.logic.process_input(Tetris.Tetris.movement.hard_drop)
        
        # Game should not be done yet if it just started
        self.assertFalse(self.logic.is_game_over)

    def test_update(self):
        """Verify that game update ticks properly."""
        for _ in range(5):
            self.logic.update()
        self.assertFalse(self.logic.is_game_over)
        
    def test_restart(self):
        """Verify the restart function resets the game state."""
        self.logic.process_input(Tetris.Tetris.movement.hard_drop)
        self.logic.restart()
        self.assertEqual(self.logic.score, 0)
        self.assertFalse(self.logic.is_game_over)


class TestApplicationGraphics(unittest.TestCase):
    """Test the full Application with graphics enabled via pybind11."""

    @classmethod
    def setUpClass(cls):
        """Create and start the application once for all tests."""
        cls.app = Tetris.Application()
        res = cls.app.start()
        if res != 0:
            raise Exception("Application failed to start. Is a display/X server available?")

    @classmethod
    def tearDownClass(cls):
        """Clean up the application window and resources."""
        cls.app.shutdown()

    def test_application_initialization(self):
        """Verify application starts correctly and exposes logic."""
        self.assertTrue(self.app.is_running())
        self.assertFalse(self.app.logic.is_game_over)

    def test_application_update(self):
        """Run the application frame by frame to ensure stability."""
        for _ in range(10):
            self.app.update()
        self.assertTrue(self.app.is_running())
        
    def test_logic_through_application(self):
        """Test interacting with the logic module through the running Application."""
        self.app.logic.process_input(Tetris.Tetris.movement.right)
        self.app.update()
        self.assertTrue(self.app.is_running())


if __name__ == "__main__":
    unittest.main()
