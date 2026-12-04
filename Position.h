#pragma once
#include <iostream>
#include <algorithm>
#include "Utils.h"

class Position {
    private:
        const int boundX;
        const int boundY;
        int x;
        int y;

        void setX(int x) {
            this->x = utils::clamp(x, 0, boundX);
        }
        void setY(int y) {
            this->y = utils::clamp(y, 0, boundY);
        }

    protected: // means only child classes can access these
        Position(int x, int y, int boundX, int boundY) : 
            boundX(boundX), 
            boundY(boundY), 
            x(utils::clamp(x, 0, boundX)),
            y(utils::clamp(y, 0, boundY)) {}

        void set(double x, double y) {
            this->setX(x);
            this->setY(y);
        }

    public:
        // const here allows the function to be called on const Position objects
        // const means you cant modify x or y in this function, if you tried it would throw an error
        double getXCoord() const {
            return x;
        }
        double getYCoord() const {
            return y;
        }
};

class TilePos; // needs to be declared here so that ScreenPos can use it in its setFromTilePos function

class ScreenPos : public Position {
    private:
        // TODO: change bounds
        static const int boundX = 320;
        static const int boundY = 240;
    public:
        ScreenPos(int x, int y) : Position(x, y, boundX, boundY) {}

        // comments explaining this syntax are above TilePos's set
        void set(const ScreenPos& pos) {
            Position::set(pos.getXCoord(), pos.getYCoord());
        }
        
        void setFromTilePos(const TilePos& pos); 
        // cant define this here because it uses a TilePos function, and TilePos's functions are defined after ScreenPos 
        // it is defined after TilePos
};

class TilePos : public Position {
    // TilePos also uses pixel coordinates, but it is only the area inside the game board
    // each tile is tileWidth x tileHeight in pixels

    // getTileX and getTileY return the tile that the position is in
    // for example getTileX returns a number 0-9 if the grid is 10 tiles in the x direction
    private:
        // static means that a variable is initialized before an object is constructed
        // static variables are shared across all instances of the class, and they are initialized only once
        // static variables "belong" to the class, not to any specific instance of the class
        
        static const int boundX = utils::boardWidthPixels;
        static const int boundY = utils::boardHeightPixels;

        static const int tileWidth = utils::tileWidth;
        static const int tileHeight = utils::tileHeight;

        static const int boardOffsetX = utils::gameBoardOffsetX;
        static const int boardOffsetY = utils::gameBoardOffsetY;

        TilePos(int x, int y) : Position(x, y, boundX, boundY) {}
    public:
        static TilePos fromBoard(int x, int y) { return TilePos(((x + 1) * tileWidth) - tileWidth / 2, (y + 1) * tileHeight - tileHeight / 2); }
        static TilePos fromCoordinates(int x, int y) { return TilePos(x, y); }

        ScreenPos toScreenPos() const {
            return ScreenPos((getXCoord() * tileWidth) + boardOffsetX, (getYCoord() * tileHeight) + boardOffsetY);
        }
        
        // these have to divide by tileWidth and tileHeight, which are in pixels.
        int getTileY() const {
            return getYCoord() / tileHeight;
        }
        int getTileX() const {
            return getXCoord() / tileWidth;
        }

        // trying to avoid accidently using a screen pos as a tile pos, so this is the only way you can set a position
        // :: is the scope resolution operator, it allows you to access a member of a class or namespace
        // . is the member access operator, it allows you to access a member of an object, so its not used here
        // & gets the reference ot the object so a copy isnt made, which is more efficient
        // const here means that the function isnt allowed to modify the object it is called on, so you can call this function on a const object
        // since we are getting the refrence to save memory but we dont want to modify the original object, const is used
        void setCoordinates(const TilePos& pos) {
            Position::set(pos.getXCoord(), pos.getYCoord());
        }
};

// here is the definition of the ScreenPos function that couldn't be defined earlier
inline void ScreenPos::setFromTilePos(const TilePos& pos) {
    set(pos.toScreenPos());
}
