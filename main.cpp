#include "SDL_Plotter.h"
#include "Maze.h"
#include "Player.h"
#include "Enemy.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <fstream>
#include <vector>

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

string mazeFileName(int n)
{
    if(n == 1) return "maze.txt";
    return "maze" + to_string(n) + ".txt";
}

int chooseMaze()
{
    const string stateFile = "last_maze.txt";

    int last = 0;
    ifstream in(stateFile);
    if(in) in >> last;
    in.close();

    int mazeNumber;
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

    srand(time(nullptr));

    string mazeFile = mazeFileName(chooseMaze());
    cout << "Loading " << mazeFile << endl;

    if(!maze.load(mazeFile))
    {
        cout << "Could not load " << mazeFile << endl;
        return 1;
    }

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
    vector<Enemy> enemies;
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

    maze.draw(g);
    for(size_t i = 0; i < enemies.size(); i++) enemies[i].draw(g);
    ball.draw(g);
    g.update();

    int room;
    int lastRoom = 0;
    int score = 0;
    int lives = 3;

    while(!g.getQuit())
    {
        while(g.kbhit())
        {
            ball.setDirection(g.getKey());
        }

        bool moved = ball.move(g, maze);

        // Enemies: move first, then draw them all (prevents them from erasing each other).
        for(size_t i = 0; i < enemies.size(); i++)
            enemies[i].update(g, maze, ball.getPosition(), ball.getDirection());
        for(size_t i = 0; i < enemies.size(); i++)
            enemies[i].draw(g);
        ball.draw(g);   // The player is always drawn on top.

        // You got caught?
        bool caught = false;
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

            if(lives == 0)
            {
                for(int y = 0; y < g.getRow(); y++)
                    for(int x = 0; x < g.getCol(); x++)
                        g.plotPixel(x, y, color(200, 30, 30));
                g.update();
                cout << "Game over! Final score: " << score << endl;
                g.Sleep(3000);
                break;
            }

            g.Sleep(600);
            while(g.kbhit()) g.getKey();    // discard pending keys
            resetGame(g, maze, ball, enemies);
            lastRoom = 0;
            continue;
        }

        if(moved)
        {
            // Eat the pellet on the tile the player is standing on.
            int col = ball.getPosition().x / CELL_SIZE;
            int row = ball.getPosition().y / CELL_SIZE;
            if(maze.eatPellet(col, row))
            {
                score += 10;
                cout << "Score: " << score << endl;
            }

            // Win: every pellet eaten.
            if(maze.pelletsLeft() == 0)
            {
                for(int y = 0; y < g.getRow(); y++)
                    for(int x = 0; x < g.getCol(); x++)
                        g.plotPixel(x, y, color(30, 170, 60));
                g.update();
                cout << "You win! Final score: " << score << endl;
                g.Sleep(3000);
                break;
            }

            // Pick up a room token for bonus points.
            int tokenRoom = maze.takeToken(ball.getPosition().x, ball.getPosition().y);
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

    return 0;
}