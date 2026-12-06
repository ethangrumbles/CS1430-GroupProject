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
    vector<color> sprite;   // color of each pixel of the image
    vector<bool>  opaque;   // true = drawn, false = transparent
    int spriteW, spriteH;   // image size

    bool canFit(SDL_Plotter& p, const Maze& m, int cx, int cy) const;
    void erase(SDL_Plotter& p, const Maze& m) const;

public:
    Player(point start, int radius = 7, int speed = 2);

    void  setDirection(char key);                      // feed it getKey()
    bool  move(SDL_Plotter& p, const Maze& m);         // true if it moved
    void  draw(SDL_Plotter& p) const;                  // paint the ball
    [[nodiscard]] point getPosition() const;
    bool loadSprite(const char* file);
    [[nodiscard]] point getDirection() const { return point(dx, dy); }
    [[nodiscard]] int   getRadius()    const { return radius; }
    void  setPosition(point p);
};

#endif // PLAYER_H_
