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

    bool atCenter() const;
    void chooseDirection(const Maze& m, int targetCol, int targetRow);
    void erase(SDL_Plotter& p, const Maze& m) const;

public:
    Enemy(point start, color c, int mode = CHASE,
          int startDelay = 0, int radius = 7, int speed = 1);

    bool  loadSprite(const char* file);
    void  update(SDL_Plotter& p, const Maze& m, point playerPos, point playerDir);
    void  draw(SDL_Plotter& p) const;
    void  reset();
    bool  touches(point p, int otherRadius) const;
    point getPosition() const;
};

#endif // ENEMY_H_