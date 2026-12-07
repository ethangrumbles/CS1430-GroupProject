/*
 * Author: Ethan Grumbles, Isaac McCollum, Jacob Guerrero, Jarrett Martin, Pablo LaraMunoz
 * File: Player.h
 * Assignment Title: Player.h - Group 5 Project
 * Assignment Description: Declares the Player class, which stores the player's position,
 * direction, and sprite, and lists the functions for movement, collision, and drawing.
 * Due Date: 12/06/2026
 * Date Created: 11/05/2026
 * Date Last Modified: 12/06/2026
 */

#ifndef PLAYER_H_
#define PLAYER_H_

#include "SDL_Plotter.h"
#include "Maze.h"
#include <vector>
using namespace std;

class Player {
private:
    int x, y;               // center, in pixels
    int radius;             // ball radius in pixels
    int speed;              // pixels per frame
    int dx, dy;             // direction currently moving
    int wantDx, wantDy;     // direction the player last asked for
    vector<color> sprite;   // colores de cada píxel de la imagen
    vector<bool>  opaque;   // true = se pinta, false = transparente
    int spriteW, spriteH;   // tamaño de la imagen

    //description: checks if the player fits at center (cx, cy)
    //return: true if no wall is in the way
    //precondition: maze is loaded
    //postcondition: nothing changes
    bool canFit(SDL_Plotter& p, const Maze& m, int cx, int cy) const;

    //description: erases the player by repainting the maze under it
    //return: none
    //precondition: maze is loaded
    //postcondition: the player's area shows the maze
    void erase(SDL_Plotter& p, const Maze& m) const;

public:
    Player(point start, int radius = 7, int speed = 2);

    //description: sets the requested direction from a key
    //return: none
    //precondition: key comes from getKey()
    //postcondition: wanted direction is updated if the key is valid
    void  setDirection(char key);

    //description: moves the player one step
    //return: true if it moved
    //precondition: maze is loaded
    //postcondition: position is updated if the path is open
    bool  move(SDL_Plotter& p, const Maze& m);

    //description: draws the player
    //return: none
    //precondition: plotter is initialized
    //postcondition: player is plotted at its position
    void  draw(SDL_Plotter& p) const;

    //description: gets the player's center
    //return: position in pixels
    //precondition: none
    //postcondition: nothing changes
    [[nodiscard]] point getPosition() const;

    //description: loads the player image from a file
    //return: true if loaded
    //precondition: file is a valid BMP
    //postcondition: sprite is stored for drawing
    bool loadSprite(const char* file);

    //description: gets the current direction
    //return: point (dx, dy)
    //precondition: none
    //postcondition: nothing changes
    [[nodiscard]] point getDirection() const { return point(dx, dy); }

    //description: gets the player's radius
    //return: radius in pixels
    //precondition: none
    //postcondition: nothing changes
    [[nodiscard]] int   getRadius()    const { return radius; }

    //description: places the player at a point
    //return: none
    //precondition: p is an open spot in the maze
    //postcondition: player's center is p
    void  setPosition(point p);
};

#endif // PLAYER_H_
