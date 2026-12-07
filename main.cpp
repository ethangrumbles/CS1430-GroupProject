/*
 * Author: Ethan Grumbles, Isaac McCollum, Jacob Guerrero, Jarrett Martin, Pablo LaraMunoz
 * File: main.cpp
 * Assignment Title: main.cpp - Group 5 Project
 * Assignment Description: Contains the game loop for the maze chase game. It picks a random maze,
 * handles keyboard input, moves the player and enemies, tracks score and lives,
 * and checks for the win and lose conditions.
 * Due Date: 12/06/2026
 * Date Created: 11/05/2026
 * Date Last Modified: 12/06/2026
 */

#include "SDL_Plotter.h"
#include "Maze.h"
#include "Player.h"
#include "Enemy.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>
#include <vector>

//Data Abstraction
const int TOTAL_MAZES = 5;
const int NUM_ENEMIES = 4;

const color ENEMY_COLORS[NUM_ENEMIES] = {
    color(255, 60, 60),
    color(255, 150, 200),
    color(60, 220, 255),
    color(255, 170, 40)
};

// 2 chase directly and 2 use ambush tactics.
const int ENEMY_MODE[NUM_ENEMIES] = { CHASE, AMBUSH, CHASE, AMBUSH };

// Returns the file name for maze number n.
string mazeFileName(int n)
{
    if(n == 1) return "maze.txt";
    return "maze" + to_string(n) + ".txt";
}

// Picks a random maze that is different from the last one played.
int chooseMaze()
{
    const string stateFile = "last_maze.txt";
    int last = 0;
    int mazeNumber;

    ifstream in(stateFile);
    if(in) in >> last;
    in.close();

    do {
        mazeNumber = rand() % TOTAL_MAZES + 1;
    } while(mazeNumber == last);

    ofstream out(stateFile);
    out << mazeNumber;
    out.close();

    return mazeNumber;
}

// Redraw everything and return everyone to their starting positions.
void resetGame(SDL_Plotter& g, Maze& maze, Player& ball, vector<Enemy>& enemies)
{
    maze.draw(g);
    ball.setPosition(maze.getStart());
    for(size_t i = 0; i < enemies.size(); i++) enemies[i].reset();
    for(size_t i = 0; i < enemies.size(); i++) enemies[i].draw(g);
    ball.draw(g);
    g.update();
}

int main(int argc, char* argv[])
{
    Maze maze;
    vector<Enemy> enemies;
    int room;
    int lastRoom = 0;
    int score = 0;
    int lives = 3;
    int col, row, tokenRoom;
    bool moved, caught;
    bool won = false;
    string mazeFile;

    //Input
    srand(time(nullptr));

    mazeFile = mazeFileName(chooseMaze());
    cout << "Loading " << mazeFile << endl;

    if(!maze.load(mazeFile))
    {
        cout << "Could not load " << mazeFile << endl;
        return 1;
    }

    // The window and player are created here because they need the loaded maze.
    SDL_Plotter g(
        maze.getHeightPx(),
        maze.getWidthPx()
    );

    Player ball(maze.getStart());

    if(!ball.loadSprite("player.bmp"))
    {
        cout << "Could not load player.bmp. Using default player." << endl;
    }

    // ---- Enemies: one per room (1..4) ----
    for(int i = 0; i < NUM_ENEMIES; i++)
    {
        point spawn;
        if(!maze.getRoomCenter(i + 1, spawn))
        {
            cout << "Room " << i + 1 << " not found, enemy skipped." << endl;
            continue;
        }

        // They leave staggered: about 1.5 s, 2.5 s, 3.5 s, 4.5 s.
        Enemy e(spawn, ENEMY_COLORS[i], ENEMY_MODE[i], 150 + i * 100);

        string file = "enemy" + to_string(i + 1) + ".bmp";
        if(!e.loadSprite(file.c_str()))
        {
            cout << "Could not load " << file << ". Using colored circle." << endl;
        }

        enemies.push_back(e);
    }

    //Process
    maze.draw(g);
    for(size_t i = 0; i < enemies.size(); i++) enemies[i].draw(g);
    ball.draw(g);
    g.update();

    while(!g.getQuit())
    {
        while(g.kbhit())
        {
            ball.setDirection(g.getKey());
        }

        moved = ball.move(g, maze);

        // Enemies: move first, then draw them all (prevents them from erasing each other).
        for(size_t i = 0; i < enemies.size(); i++)
            enemies[i].update(g, maze, ball.getPosition(), ball.getDirection());

        for(size_t i = 0; i < enemies.size(); i++)
            enemies[i].draw(g);
        ball.draw(g);   // The player is always drawn on top.

        // You got caught?
        caught = false;
        for(size_t i = 0; i < enemies.size(); i++)
        {
            if(enemies[i].touches(ball.getPosition(), ball.getRadius()))
            {
                caught = true;
                break;
            }
        }

        g.update();

        if(caught)
        {
            lives--;
            cout << "Caught by an enemy! Lives left: " << lives << endl;

            if(lives == 0) break;

            g.Sleep(600);
            while(g.kbhit()) g.getKey();    // discard pending keys
            resetGame(g, maze, ball, enemies);
            lastRoom = 0;
            continue;
        }

        if(moved)
        {
            // Eat the pellet on the tile the player is standing on.
            col = ball.getPosition().x / CELL_SIZE;
            row = ball.getPosition().y / CELL_SIZE;
            if(maze.eatPellet(col, row))
            {
                score += 10;
                cout << "Score: " << score << endl;
            }

            // Win: every pellet eaten.
            if(maze.pelletsLeft() == 0)
            {
                won = true;
                break;
            }

            // Pick up a room token for bonus points.
            tokenRoom = maze.takeToken(ball.getPosition().x, ball.getPosition().y);
            if(tokenRoom)
            {
                score += 50;
                cout << "Room " << tokenRoom << " token! Score: " << score << endl;
            }

            room = maze.getRoomAt(
                ball.getPosition().x,
                ball.getPosition().y
            );

            if(room != lastRoom)
            {
                if(room)
                {
                    cout << "Ball entered room " << room << endl;
                }
                lastRoom = room;
            }
        }

        g.Sleep(10);
    }

    //Output
    if(lives == 0 || won)
    {
        // Green screen for a win, red screen for game over.
        color endColor = won ? color(30, 170, 60) : color(200, 30, 30);

        for(int y = 0; y < g.getRow(); y++)
            for(int x = 0; x < g.getCol(); x++)
                g.plotPixel(x, y, endColor);
        g.update();

        cout << (won ? "You win!" : "Game over!")
             << " Final score: " << score << endl;
        g.Sleep(3000);
    }

    //Assumptions
    // - The files maze.txt and maze2.txt to maze5.txt are in the working
    //   directory and have a valid maze format.
    // - The program can read and write last_maze.txt in that directory.
    // - TOTAL_MAZES is at least 2; otherwise chooseMaze() could loop forever.
    // - Each maze has rooms 1 to 4. If a room is missing, its enemy is skipped.
    // - player.bmp and enemy1.bmp to enemy4.bmp are optional; a default
    //   drawing is used if they cannot be loaded.
    // - SDL and the SDL_Plotter library are installed and configured.
    // - The user controls the player with the keyboard.

    return 0;
}
