# Quoridor CLI (C)

A terminal-based two-player implementation of the strategy board game **Quoridor** written in C, inspired by [thequoridor.com](https://thequoridor.com/).

---

## Features

- **9×9 Grid & 17×17 Coordinate Representation:** Renders playable cells (`1`–`9`) interleaved with wall grooves and intersections (`a`–`h`), along with turn tracking, remaining wall counts, and an ASCII title banner.
- **Full Pawn Movement (`mover.c`):**
  - Standard orthogonal movement (`W`, `A`, `S`, `D`).
  - Straight jump over an adjacent opponent pawn (`W`, `A`, `S`, `D`) when the space behind them is unobstructed.
  - Diagonal sidestep jumps (`Q`, `E`, `Z`, `C`) permitted strictly when a wall or board edge blocks a straight jump over an adjacent opponent.
- **2-Block Wall Placement & Validation (`wallputter.c`):**
  - Enforces a 10-wall limit per player.
  - Places horizontal (`_`) and vertical (`|`) walls spanning strictly **2 cells and 1 shared intersection** (`even, odd, even` alignment), preventing overlapping or crossing walls and out-of-bounds placements.
- **Pathfinding & Anti-Trap Check (`blockchecker.c`):**
  - Uses DFS with a 9×9 visited matrix (`memo`) to verify that both players still have at least one valid path to their target row before finalizing any wall placement.
- **Build Automation (`Makefile`):**
  - Incremental compilation with `gcc`, `-Wall -Wextra`, and cleanup targets.

---

## Build & Run

### Using `make` (Recommended)
```bash
make        # Compiles source files and builds the ./quoridor binary
./quoridor  # Runs the game
```

Additional `make` targets:
```bash
make run    # Builds and immediately starts the game
make clean  # Removes compiled object files (.o) and the binary
```

### Manual Compilation
```bash
gcc -Wall -Wextra main.c initialiser.c mover.c wallputter.c blockchecker.c printboard.c -o quoridor
./quoridor
```

---

## Input Format

### 1. Move Pawn (`M`)
```text
M <DIRECTION>
```
- **Orthogonal / Straight Jump:** `W` (Up), `A` (Left), `S` (Down), `D` (Right)
  - *Note:* Use standard `W A S D` even when jumping straight over an adjacent opponent.
- **Diagonal Jump (when blocked behind opponent):**
  - `Q` — Up-Left
  - `E` — Up-Right
  - `Z` — Down-Left
  - `C` — Down-Right

**Examples:**
```text
M S    # Move down (or jump straight down over opponent)
M E    # Jump diagonally up-right
```

### 2. Place Wall (`W`)
```text
W <row> <col> <h|v>
```
Every wall spans **2 cells** along a groove (`a`–`h`), starting from a cell index (`1`–`8`):
- **Horizontal Wall (`h`):** `W <groove a-h> <start_col 1-8> h`
  - Places a horizontal wall in groove `<a-h>` spanning `<start_col>` and `<start_col + 1>`.
- **Vertical Wall (`v`):** `W <start_row 1-8> <groove a-h> v`
  - Places a vertical wall in groove `<a-h>` spanning `<start_row>` and `<start_row + 1>`.

**Examples:**
```text
W e 5 h    # Horizontal wall in groove 'e' blocking columns 5 and 6
W 5 d v    # Vertical wall in groove 'd' blocking rows 5 and 6
```

---

## Project Structure

```text
├── Makefile          # Build configuration and helper targets
├── .gitignore        # Ignores compiled binaries and object files
├── game.h            # PlayerData and Game structs + function declarations
├── main.c            # Game loop, input parsing, win condition check, memory cleanup
├── initialiser.c     # Initializes player positions, wall counts, and the 17×17 board
├── mover.c           # Handles standard, straight-jump, and diagonal pawn movement
├── wallputter.c      # Validates and places 2-block horizontal/vertical walls
├── blockchecker.c    # DFS pathfinding check to prevent completely trapping a player
├── printboard.c      # Renders the ASCII banner, 17×17 board, instructions, and HUD
├── LICENSE           # Gives the open source license 
└── README.md         # Project documentation
```
