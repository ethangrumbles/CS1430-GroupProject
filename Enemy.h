/*
 * Author: Ethan Grumbles, Isaac McCollum, Jacob Guerrero, Jarrett Martin, Pablo LaraMunoz
 * File: Enemy.h
 * Assignment Title: Enemy.h - Group 5 Project
 * Assignment Description: Declares the Enemy class, which stores an enemy's position, spawn point, mode,
 * and sprite, and lists the functions for updating, pathfinding, and drawing.
 * Due Date: 12/06/2026
 * Date Created: 11/05/2026
 * Date Last Modified: 12/06/2026
 */

#ifndef ENEMY_H_
#define ENEMY_H_

#include "SDL_Plotter.h"
#include "Maze.h"
#include <vector>
using namespace std;

enum EnemyMode { CHASE, AMBUSH };

class Enemy {
private:
    int x, y;               // center in pixels
    int startX, startY;     // spawn position
    int radius;
    int speed;              // pixels per frame (must divide CELL_SIZE: 1, 2, 4, 5)
    int dx, dy;             // current direction
    int mode;               // CHASE or AMBUSH
    int delay, startDelay;  // waiting frames before starting to move

    color         fallback; // circle color if no image is available
    vector<color> sprite;
    vector<bool>  opaque;
    int           spriteW, spriteH;

    //description: checks if the enemy is centered on a tile
    //return: true if centered
    //precondition: none
    //postcondition: nothing changes
    bool atCenter() const;

    //description: picks a direction toward the target tile
    //return: none
    //precondition: enemy is at a tile center
    //postcondition: dx and dy are updated
    void chooseDirection(const Maze& m, int targetCol, int targetRow);

    //description: erases the enemy by repainting the maze under it
    //return: none
    //precondition: maze is loaded
    //postcondition: the enemy's area shows the maze
    void erase(SDL_Plotter& p, const Maze& m) const;

public:
    Enemy(point start, color c, int mode = CHASE,
          int startDelay = 0, int radius = 7, int speed = 1);

    //description: loads the enemy image from a file
    //return: true if loaded
    //precondition: file is a valid BMP
    //postcondition: sprite is stored for drawing
    bool  loadSprite(const char* file);

    //description: updates the enemy for one frame
    //return: none
    //precondition: maze is loaded
    //postcondition: enemy moves, or its delay decreases
    void  update(SDL_Plotter& p, const Maze& m, point playerPos, point playerDir);

    //description: draws the enemy (sprite or colored circle)
    //return: none
    //precondition: plotter is initialized
    //postcondition: enemy is plotted
    void  draw(SDL_Plotter& p) const;

    //description: returns the enemy to its spawn
    //return: none
    //precondition: none
    //postcondition: position and delay are restored
    void  reset();

    //description: checks for a collision with a circle
    //return: true if they touch
    //precondition: p is a center in pixels
    //postcondition: nothing changes
    bool  touches(point p, int otherRadius) const;

    //description: gets the enemy's center
    //return: position in pixels
    //precondition: none
    //postcondition: nothing changes
    point getPosition() const;
};

#endif // ENEMY_H_
