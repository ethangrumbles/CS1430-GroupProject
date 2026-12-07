# CS1430-GroupProject
# Maze Game

A maze game written in C++ with `SDL_Plotter`. Move around the maze, eat all the pellets and avoid the four enemies.

## How to Play

- Move the player with the keyboard.
- Eat every pellet to win.
- You have 3 lives. If an enemy touches you, you lose one and everyone returns to the start.
- The game ends with a green screen if you win, or a red screen if you lose all your lives.
- The score and game messages appear in the console.

| Item       | Points |
|------------|--------|
| Pellet     | 10     |
| Room token | 50     |

## Enemies

There is one enemy per room. They leave one at a time, after about 1.5, 2.5, 3.5 and 4.5 seconds.

| Enemy | Color (without image) | Behavior |
|-------|-----------------------|----------|
| 1     | Red                   | Chase    |
| 2     | Pink                  | Ambush   |
| 3     | Cyan                  | Chase    |
| 4     | Orange                | Ambush   |

**Chase** enemies follow the player directly. **Ambush** enemies use the player's direction to cut them off.

## Project Structure

| File            | Purpose |
|-----------------|---------|
| `main.cpp`      | Game setup, main loop, score and lives |
| `Maze.h/.cpp`   | Loads and draws the maze, pellets, tokens and rooms |
| `Player.h/.cpp` | Player movement and drawing |
| `Enemy.h/.cpp`  | Enemy movement, behavior and collisions |
| `SDL_Plotter.*` | Window, pixels and keyboard input |

## Game Files

Place these files in the folder where the program runs:

- `maze.txt`, `maze2.txt` ... `maze5.txt`: the five mazes (required).
- `player.bmp`: player image (optional).
- `enemy1.bmp` ... `enemy4.bmp`: enemy images (optional).

A random maze is chosen each game, never the same one twice in a row. The last maze played is saved in `last_maze.txt`.

Each character in a maze file is a 20x20 pixel tile, and `S` marks the player's start.

## Build and Run

Requirements: a C++17 compiler and SDL2, set up for `SDL_Plotter`.

Open the project in your IDE with SDL2 linked, then build and run. From a terminal on Linux or macOS, a typical command is:

```bash
g++ -std=c++17 *.cpp -o maze_game $(sdl2-config --cflags --libs)
./maze_game
```

If your version of `SDL_Plotter` uses sound, also add `-lSDL2_mixer`.

## Authors

- Ethan Grumbles, Isaac McCollum, Jacob Guerrero, Jarrett Martin, & Pablo LaraMunoz
