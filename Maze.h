/*
 * Author: Ethan Grumbles, Isaac McCollum, Jacob Guerrero, Jarrett Martin, Pablo LaraMunoz
 * File: Maze.h
 * Assignment Title: Maze.h - Group 5 Project
 * Assignment Description: Declares the Maze class, which stores the map grid, the pellets,
 * and the bonus tokens, and lists the functions used to load, draw, and check the maze.
 * Due Date: 12/06/2026
 * Date Created: 11/05/2026
 * Date Last Modified: 12/06/2026
 */

#ifndef MAZE_H_
#define MAZE_H_

#include <string>
#include <vector>
#include "SDL_Plotter.h"

const int CELL_SIZE = 20;   // each map character is a 20x20 pixel tile

class Maze {
private:
    vector<string> grid;
    point tokenPos[4];                        // pixel center of each room's token
    bool  tokenAlive[4];                      // true = token still in that room
    vector<vector<bool>> pellet;

    //description: gets the tile under a pixel
    //return: tile character
    //precondition: maze is loaded
    //postcondition: nothing changes
    char   tileAt(int x, int y) const;

public:
    //description: loads the maze from a file
    //return: false if missing or invalid
    //precondition: filename is a maze text file
    //postcondition: maze data is stored
    bool   load(const string& filename);

    //description: gets the maze width
    //return: width in pixels
    //precondition: maze is loaded
    //postcondition: nothing changes
    int    getWidthPx()  const;

    //description: gets the maze height
    //return: height in pixels
    //precondition: maze is loaded
    //postcondition: nothing changes
    int    getHeightPx() const;

    //description: gets the number of columns
    //return: column count
    //precondition: maze is loaded
    //postcondition: nothing changes
    int    getCols()     const;

    //description: gets the number of rows
    //return: row count
    //precondition: maze is loaded
    //postcondition: nothing changes
    int    getRows()     const;

    //description: checks if a tile is not a wall (for enemies)
    //return: true if open
    //precondition: maze is loaded
    //postcondition: nothing changes
    bool   isOpen(int col, int row) const;

    //description: gets the start cell 'S'
    //return: its center in pixels
    //precondition: maze is loaded and has an 'S'
    //postcondition: nothing changes
    point  getStart()    const;

    //description: draws the whole maze
    //return: none
    //precondition: maze is loaded
    //postcondition: maze is plotted
    void   draw(SDL_Plotter& p) const;

    //description: repaints a pixel rectangle of the maze
    //return: none
    //precondition: (x0, y0) and (x1, y1) are its corners
    //postcondition: that area is plotted again
    void   redraw(SDL_Plotter& p, int x0, int y0, int x1, int y1) const;

    //description: checks the grid for a wall at a pixel
    //return: true if wall
    //precondition: maze is loaded
    //postcondition: nothing changes
    bool   isWall(SDL_Plotter& p, int x, int y) const;

    //description: finds the room at a pixel
    //return: 1-4 inside a room, else 0
    //precondition: maze is loaded
    //postcondition: nothing changes
    int    getRoomAt(int x, int y) const;

    //description: checks for a pellet on a tile
    //return: true if there is one
    //precondition: maze is loaded
    //postcondition: nothing changes
    bool   hasPellet(int col, int row) const;

    //description: eats the pellet on a tile
    //return: true if there was one
    //precondition: maze is loaded
    //postcondition: that tile has no pellet
    bool   eatPellet(int col, int row);

    //description: counts the remaining pellets
    //return: number of pellets
    //precondition: maze is loaded
    //postcondition: nothing changes
    int    pelletsLeft() const;

    //description: picks up a token at a pixel
    //return: room number (1-4), or 0 if none
    //precondition: maze is loaded
    //postcondition: a picked token is removed
    int    takeToken(int x, int y);

    //description: counts the remaining tokens
    //return: number of tokens
    //precondition: maze is loaded
    //postcondition: nothing changes
    int    tokensLeft() const;

    //description: gets the center of a room
    //return: false if the room does not exist
    //precondition: maze is loaded
    //postcondition: out holds the center if found
    bool   getRoomCenter(int room, point& out) const;
};

#endif // MAZE_H_
