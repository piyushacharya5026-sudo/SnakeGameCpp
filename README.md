# SnakeGameC++

A 2D graphical Snake Game built with **C++17** and **raylib**, featuring Classic and Target (100-point immediate win) modes, difficulty levels, pause/restart controls, and a **Player Record Management System** backed by binary file persistence (`data/players.dat`).

## Features
- **Two Game Modes:**
  - **Classic Mode:** Play for the highest score until wall or self-collision.
  - **Target Mode:** Immediate victory as soon as the score reaches **100 points**.
- **Difficulty Levels:** Easy, Medium, and Hard (adjusts snake movement speed).
- **Controls:** `ENTER` (Start), `P` (Pause/Resume), `R` (Restart), `M` (Switch Mode), `F` (Change Difficulty), `Arrow Keys` / `WASD` (Move).
- **Player Record Management (`data/players.dat`):** Add (`N`), switch active player (`TAB`), delete (`DEL`), and auto-save match results (`highScore`, `wins`, `gamesPlayed`).

## Project Structure
- `src/Types.h` — Shared structs and enums
- `src/Snake.h` / `src/Snake.cpp` — Encapsulated Snake movement, turn locking, and collision checks
- `src/PlayerManager.h` / `src/PlayerManager.cpp` — Player CRUD and binary `.dat` file I/O
- `src/main.cpp` — `raylib` game loop, HUD, and mode/win rules
- `data/players.dat` — Binary player records file
- `docs/PROJECT_DOCS.md` — Architecture and design notes

## Build & Run (Fedora / Linux)
```bash
sudo dnf install -y gcc-c++ raylib-devel
g++ -std=c++17 -Wall -Wextra src/main.cpp src/Snake.cpp src/PlayerManager.cpp -o snake_game -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./snake_game
```
### macOS (Homebrew)
```bash
brew install raylib
g++ -std=c++17 -Wall -Wextra src/main.cpp src/Snake.cpp src/PlayerManager.cpp -o snake_game \
  -I$(brew --prefix raylib)/include -L$(brew --prefix raylib)/lib \
  -lraylib -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo
./snake_game
```

### PowerShell
```
g++ -std=c++17 -Wall -Wextra src/main.cpp src/Snake.cpp src/PlayerManager.cpp -o snake_game.exe -lraylib -lopengl32 -lgdi32 -lwinmm
.\snake_game.exe
```