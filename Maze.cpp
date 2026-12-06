#include "Maze.h"
#include <fstream>
#include <SDL2/SDL.h>

// ---- Colors -------------------------------------------------------------
const color WALL_COLOR  (0, 40, 90);
const color FLOOR_COLOR (5, 5, 20);

const color ROOM_COLOR[4] =
{
    color(220, 40, 40),    // red
    color(30, 170, 60),    // green
    color(150, 60, 210),   // purple
    color(235, 120, 0)     // orange
};

bool Maze::load(const string& filename){
    ifstream in(filename.c_str());
    if(!in) in.open(("../" + filename).c_str());
    if(!in) return false;

    grid.clear();
    string line;
    bool hasStart = false;

    while(getline(in, line)){
        if(!line.empty() && line[line.size()-1] == '\r') line.erase(line.size()-1);
        if(line.empty()) continue;
        if(!grid.empty() && line.size() != grid[0].size()) return false;
        if(line.find('S') != string::npos) hasStart = true;
        grid.push_back(line);
    }
    return !grid.empty() && hasStart;
}


//  Size / lookups
int Maze::getCols()     const { return grid[0].size(); }
int Maze::getRows()     const { return grid.size(); }
int Maze::getWidthPx()  const { return getCols() * CELL_SIZE; }
int Maze::getHeightPx() const { return getRows() * CELL_SIZE; }

bool Maze::isOpen(int col, int row) const {
    if(col < 0 || row < 0 || col >= getCols() || row >= getRows()) return false;
    return grid[row][col] != '#';
}

char Maze::tileAt(int x, int y) const {
    if(x < 0 || y < 0 || x >= getWidthPx() || y >= getHeightPx()) return '#';
    return grid[y / CELL_SIZE][x / CELL_SIZE];
}

point Maze::getStart() const {
    for(size_t r = 0; r < grid.size(); r++){
        size_t c = grid[r].find('S');
        if(c != string::npos)
            return point(c * CELL_SIZE + CELL_SIZE / 2, r * CELL_SIZE + CELL_SIZE / 2);
    }
    return point(CELL_SIZE * 2, CELL_SIZE * 2);
}

int Maze::getRoomAt(int x, int y) const {
    char t = tileAt(x, y);
    return (t >= '1' && t <= '4') ? t - '0' : 0;
}

bool Maze::getRoomCenter(int room, point& out) const {
    char ch = '0' + room;
    double sumC = 0, sumR = 0;
    int count = 0;

    for(int r = 0; r < getRows(); r++)
        for(int c = 0; c < getCols(); c++)
            if(grid[r][c] == ch){ sumC += c; sumR += r; count++; }

    if(count == 0) return false;

    double cc = sumC / count;
    double cr = sumR / count;
    double best = 1e18;

    // The room tile closest to the center (so it never lands on a wall).
    for(int r = 0; r < getRows(); r++)
        for(int c = 0; c < getCols(); c++)
            if(grid[r][c] == ch){
                double d = (c - cc) * (c - cc) + (r - cr) * (r - cr);
                if(d < best){
                    best = d;
                    out = point(c * CELL_SIZE + CELL_SIZE / 2,
                                r * CELL_SIZE + CELL_SIZE / 2);
                }
            }
    return true;
}

//  Drawing
void Maze::redraw(SDL_Plotter& p,
                  int x0, int y0,
                  int x1, int y1) const
{
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;

    if (x1 >= getWidthPx())  x1 = getWidthPx()  - 1;
    if (y1 >= getHeightPx()) y1 = getHeightPx() - 1;

    for (int y = y0; y <= y1; y++)
    {
        for (int x = x0; x <= x1; x++)
        {
            char t = tileAt(x, y);

            // ROOMS
            if (t >= '1' && t <= '4')
            {
                p.plotPixel(x, y, ROOM_COLOR[t - '1']);
            }

            // WALLS
            else if (t == '#')
            {
                int tileX = x % CELL_SIZE;
                int tileY = y % CELL_SIZE;

                bool border =
                    tileX < 2 ||
                    tileY < 2 ||
                    tileX > CELL_SIZE - 3 ||
                    tileY > CELL_SIZE - 3;

                if (border)
                {
                    p.plotPixel(x, y, color(0, 255, 255));
                }
                else
                {
                    p.plotPixel(x, y, color(0, 40, 90));
                }
            }

            // FLOOR / CORRIDORS
            else
            {
                color floorColor(5, 5, 20);

                bool grid =
                    (x % 25 == 0) ||
                    (y % 25 == 0);

                if (grid)
                {
                    floorColor = color(0, 35, 70);
                }

                bool star =
                    ((x * 13 + y * 7) % 401 == 0);

                if (star)
                {
                    floorColor = color(255, 255, 180);
                }

                p.plotPixel(x, y, floorColor);
            }
        }
    }
}

void Maze::draw(SDL_Plotter& p) const {
    redraw(p, 0, 0, getWidthPx() - 1, getHeightPx() - 1);
}

// Collision: now uses the grid instead of screen colors,
// so the background does not affect collisions.
bool Maze::isWall(SDL_Plotter& p, int x, int y) const {
    return tileAt(x, y) == '#';   // tileAt returns '#' when outside the map.
}
