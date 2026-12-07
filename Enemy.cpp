/*
 * Author: Ethan Grumbles, Isaac McCollum, Jacob Guerrero, Jarrett Martin, Pablo LaraMunoz
 * File: Enemy.cpp
 * Assignment Title: Enemy.cpp - Group 5 Project
 * Assignment Description: Defines the Enemy class functions. Handles the start delay, picks a direction using a breadth first 
 *  search toward the player (or ahead of the player), checks for touching the player, and draws the enemy.
 * Due Date: 12/06/2026
 * Date Created: 11/05/2026
 * Date Last Modified: 12/06/2026
 */

#include "Enemy.h"
#include <cstdlib>
#include <queue>
#include <climits>
#include <SDL2/SDL.h>

const int AMBUSH_TILES = 4;   // How many tiles ahead the ambusher targets.

Enemy::Enemy(point start, color c, int mode, int startDelay, int radius, int speed){
    x = startX = start.x;
    y = startY = start.y;
    this->radius = radius;
    this->speed  = speed;
    this->mode   = mode;
    this->startDelay = startDelay;
    delay = startDelay;
    dx = dy = 0;
    fallback = c;
    spriteW = spriteH = 0;
}

point Enemy::getPosition() const {
    return point(x, y);
}

void Enemy::reset(){
    x = startX;
    y = startY;
    dx = dy = 0;
    delay = startDelay;
}

// True when the center is exactly at the center of a tile.
bool Enemy::atCenter() const {
    return x % CELL_SIZE == CELL_SIZE / 2 && y % CELL_SIZE == CELL_SIZE / 2;
}

// BFS from the target tile; then choose the neighbor with the shortest distance.
void Enemy::chooseDirection(const Maze& m, int tc, int tr){
    const int cols = m.getCols();
    const int rows = m.getRows();
    const int DC[4] = { 0, 0, -1, 1 };
    const int DR[4] = {-1, 1,  0, 0 };

    int sc = x / CELL_SIZE;
    int sr = y / CELL_SIZE;

    dx = dy = 0;
    if(sc == tc && sr == tr) return;   // Already at the target tile.
    if(!m.isOpen(tc, tr))    return;

    vector<int> dist(cols * rows, -1);
    queue<int> q;
    dist[tr * cols + tc] = 0;
    q.push(tr * cols + tc);

    while(!q.empty()){
        int cur = q.front();
        q.pop();
        int c = cur % cols;
        int r = cur / cols;

        for(int k = 0; k < 4; k++){
            int nc = c + DC[k];
            int nr = r + DR[k];
            if(!m.isOpen(nc, nr)) continue;
            int idx = nr * cols + nc;
            if(dist[idx] != -1) continue;
            dist[idx] = dist[cur] + 1;
            q.push(idx);
        }
    }

    int best = -1;
    int bestDist = INT_MAX;
    for(int k = 0; k < 4; k++){
        int nc = sc + DC[k];
        int nr = sr + DR[k];
        if(!m.isOpen(nc, nr)) continue;
        int d = dist[nr * cols + nc];
        if(d >= 0 && d < bestDist){
            bestDist = d;
            best = k;
        }
    }

    if(best >= 0){
        dx = DC[best];
        dy = DR[best];
    }
}

void Enemy::erase(SDL_Plotter& p, const Maze& m) const {
    m.redraw(p, x - radius, y - radius, x + radius, y + radius);
}

// Moves the enemy (erases its previous drawing). Drawing is handled by main() using draw().
void Enemy::update(SDL_Plotter& p, const Maze& m, point playerPos, point playerDir){
    if(delay > 0){
        delay--;
        return;
    }

    // Player's tile
    int pc = playerPos.x / CELL_SIZE;
    int pr = playerPos.y / CELL_SIZE;
    int tc = pc, tr = pr;

    // The ambusher targets a position ahead of the player (if far away).
    if(mode == AMBUSH){
        int ec = x / CELL_SIZE;
        int er = y / CELL_SIZE;
        if(abs(ec - pc) + abs(er - pr) > AMBUSH_TILES){
            for(int k = AMBUSH_TILES; k > 0; k--){
                int c = pc + playerDir.x * k;
                int r = pr + playerDir.y * k;
                if(m.isOpen(c, r)){
                    tc = c;
                    tr = r;
                    break;
                }
            }
        }
    }

    bool moved = false;
    for(int step = 0; step < speed; step++){
        if(atCenter()) chooseDirection(m, tc, tr);
        if(!dx && !dy) break;

        if(!moved) erase(p, m);
        x += dx;
        y += dy;
        moved = true;
    }
}

bool Enemy::touches(point p, int otherRadius) const {
    int ddx = x - p.x;
    int ddy = y - p.y;
    int reach = radius + otherRadius;
    return ddx * ddx + ddy * ddy <= reach * reach;
}

bool Enemy::loadSprite(const char* file){
    SDL_Surface* raw = SDL_LoadBMP(file);
    if(!raw) return false;

    SDL_Surface* s = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_RGBA32, 0);
    SDL_FreeSurface(raw);
    if(!s) return false;

    spriteW = s->w;
    spriteH = s->h;
    sprite.assign(spriteW * spriteH, color(0, 0, 0));
    opaque.assign(spriteW * spriteH, false);

    Uint8* base = (Uint8*)s->pixels;
    for(int j = 0; j < spriteH; j++){
        for(int i = 0; i < spriteW; i++){
            Uint8* q = base + j * s->pitch + i * 4;   // R, G, B, A
            int idx = j * spriteW + i;

            bool magenta = (q[0] == 255 && q[1] == 0 && q[2] == 255);
            bool white   = (q[0] > 240 && q[1] > 240 && q[2] > 240);

            sprite[idx] = color(q[0], q[1], q[2]);
            opaque[idx] = (q[3] > 128) && !magenta && !white;
        }
    }

    SDL_FreeSurface(s);
    return true;
}

void Enemy::draw(SDL_Plotter& p) const {
    if(spriteW > 0){
        int size = 2 * radius + 1;
        for(int j = 0; j < size; j++){
            for(int i = 0; i < size; i++){
                int sx = i * spriteW / size;
                int sy = j * spriteH / size;
                int idx = sy * spriteW + sx;

                if(opaque[idx])
                    p.plotPixel(x - radius + i, y - radius + j, sprite[idx]);
            }
        }
        return;
    }

    // Fallback: colored circle
    for(int j = -radius; j <= radius; j++){
        for(int i = -radius; i <= radius; i++){
            if(i*i + j*j <= radius*radius)
                p.plotPixel(x + i, y + j, fallback);
        }
    }
}
