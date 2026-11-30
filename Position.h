#pragma once
#include <iostream>
#include <algorithm>
#include "Utils.h"

class Position {
    private:
        const double boundX;
        const double boundY;
        double x;
        double y;

        void setX(double x) {
            this->x = utils::clamp(x, 0.0, boundX);
        }
        void setY(double y) {
            this->y = utils::clamp(y, 0.0, boundY);
        }

    protected: // means only child classes can access these
        Position(double x, double y, double boundX, double boundY) : 
            boundX(boundX), 
            boundY(boundY), 
            x(utils::clamp(x, 0.0, boundX)),
            y(utils::clamp(y, 0.0, boundY)) {}

        void set(double x, double y) {
            this->setX(x);
            this->setY(y);
        }

    public:
        // const here allows the function to be called on const Position objects
        // const means you cant modify x or y in this function, if you tried it would throw an error
        double getX() const {
            return x;
        }
        double getY() const {
            return y;
        }
};

class TilePos; // needs to be declared here so that ScreenPos can use it in its setFromTilePos function

class ScreenPos : public Position {
    private:
    // TODO: change bounds
        static const double boundX = 250.0;
        static const double boundY = 100.0;
    public:
        ScreenPos(double x, double y) : Position(x, y, boundX, boundY) {}

        // comments explaining this syntax are above TilePos's set
        void set(const ScreenPos& pos) {
            Position::set(pos.getX(), pos.getY());
        }
        
        void setFromTilePos(const TilePos& pos); 
        // cant define this here because it uses a TilePos function, and TilePos's functions are defined after ScreenPos 
        // it is defined after TilePos
};

class TilePos : public Position {
    // each tile is 1x1 in tile coordinates and tileWidth x tileHeight in screen coordinates, 
    // tilePos starts at (0,0) in the top left corner of the board and goes to (boundX, boundY) in the bottom right corner
    // for example, if there are ten tiles in the x direction, boundX will be 9.99
    // x of 9.0 is at the left edge of the 9th tile, and x of 9.99 is at the right edge of the 9th tile
    private:
        // static means that a variable is initialized before an object is constructed
        // static variables are shared across all instances of the class, and they are initialized only once
        // static variables "belong" to the class, not to any specific instance of the class
        // TODO: change bounds
        static const double boundX = 10.99;
        static const double boundY = 10.99;

        // TODO: change conversion factors
        static const double tileWidth = 10.0;
        static const double tileHeight = 10.0;
        static const double boardOffsetX = 0.0;
        static const double boardOffsetY = 0.0;

    public:
        TilePos(double x, double y) : Position(x, y, boundX, boundY) {}

        ScreenPos toScreenPos() const {
            return ScreenPos((getX() * tileWidth) + boardOffsetX, (getY() * tileHeight) + boardOffsetY);
        }
        
        // these literally just cast x and y to ints in case you need the tile pos for indexing or something
        // rounds down (truncates)
        int getTileY() const {
            return static_cast<int>(getY());
        }
        int getTileX() const {
            return static_cast<int>(getX());
        }

        // trying to avoid accidently using a screen pos as a tile pos, so this is the only way you can set a position
        // :: is the scope resolution operator, it allows you to access a member of a class or namespace
        // . is the member access operator, it allows you to access a member of an object, so its not used here
        // & gets the reference ot the object so a copy isnt made, which is more efficient
        // const here means that the function isnt allowed to modify the object it is called on, so you can call this function on a const object
        // since we are getting the refrence to save memory but we dont want to modify the original object, const is used
        void set(const TilePos& pos) {
            Position::set(pos.getX(), pos.getY());
        }
};

// here is the definition of the ScreenPos function that couldn't be defined earlier
void ScreenPos::setFromTilePos(const TilePos& pos) {
    set(pos.toScreenPos());
}
