# Arkanoid

A classic breakout-style game implemented in C++ with SDL2.

## Features

- Multiple rows of bricks (randomized colors, 2+ colors with different point values)
- Horizontally movable paddle (keyboard arrow keys + mouse support)
- Ball physics with wall and paddle bouncing (angle of incidence = angle of reflection)
- Score display (permanent, non-intrusive)
- Multiple lives - press spacebar to release balls
- Game ends when all bricks are destroyed (WIN) or all balls are lost (LOSS)

## Building

### Prerequisites

You need to install SDL2 and SDL2_ttf development libraries:

**Linux (Ubuntu/Debian):**
```bash
sudo apt-get install libsdl2-dev libsdl2-ttf-dev
```

**macOS (Homebrew):**
```bash
brew install sdl2 sdl2_ttf
```

**Windows (MSYS2):**
```bash
pacman -S mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_ttf
```

### Build Options

**Option 1: Using Make (Simple)**
```bash
make
./Arkanoid
```

**Option 2: Using CMake**
```bash
mkdir build
cd build
cmake ..
make
./Arkanoid
```

**Clean build:**
```bash
make clean
```

## Controls

- **Left/Right Arrow Keys**: Move paddle left/right
- **Mouse**: Paddle follows mouse X position
- **Spacebar**: Release ball / start new ball
- **ESC**: Quit game

## Gameplay

1. Bricks appear at the top in a randomized pattern
2. Press spacebar to release the ball
3. Use arrow keys or mouse to control the paddle
4. Ball bounces off walls, paddle, and bricks
5. Destroy all bricks to win
6. If the ball falls, press spacebar to release another ball
7. Game ends when all balls are lost or all bricks are destroyed

## Game Specifications

- **Screen Resolution**: 800x600
- **Ball Speed**: 400 pixels/second
- **Paddle Speed**: 400 pixels/second
- **Brick Points**: 100 (red/green), 50 (blue/yellow)
- **Starting Balls**: 3
- **FPS Target**: 60 FPS (with V-Sync)

## Architecture

- `Renderer`: SDL2 wrapper for drawing and text rendering
- `Game`: Main game orchestrator and state management
- `Paddle`: Player-controlled paddle with movement logic
- `Ball`: Ball entity with physics and state management
- `Brick` & `BrickGrid`: Brick management and grid layout
- `Physics`: Collision detection and reflection calculations

