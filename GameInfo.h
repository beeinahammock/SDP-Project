#pragma once
#include "Position.h"
#include "InGameTime.h"
#include "Character.h"

class Crop;

class GameInfo {
    // these must be the same as the bounds in TilePos
    // I might put these in a separate file later, but for now they are hardcoded
    // if we want to make different boards with different dimensions, 
    // we can make a file for each board and get the dimensions each game
    static constexpr int width = 10;
    static constexpr int height = 8;

    public:
        Character player = Character();

        InGameTime inGameTime;

        int sunLevels[width][height];

        Crop* crops[width][height];

        Crop* getCrop(int x, int y);

        void setCrop(int x, int y, Crop* crop);

        int getSunLevel(int x, int y);

        void setSunLevel(int x, int y, int level);

        // require to hold key later or have to wait
        void waterCrop();

        void harvestCrop();

        void plantCrop();
};
