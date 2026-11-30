#pragma once
#include "Position.h"

namespace SunMap {
    // these must be the same as the bounds in TilePos
    // I might put these in a separate file later, but for now they are hardcoded
    // if we want to make different boards with different dimensions, 
    // we can make a file for each board and get the dimensions each game
    const int width = 10;
    const int height = 10;

    int sunLevels[width][height] = {};

    int GetSunLevel(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            return -1; // Out of bounds
        }
        return sunLevels[x][y];
    }

    void setSunLevel(int x, int y, int level) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            return; // Out of bounds
        }
        sunLevels[x][y] = level;
    }
};
