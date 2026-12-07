#pragma once
#include <iostream>
#include <algorithm>
#include "Utils.h"

/// @author
/// @brief Stores a pixel position clamped to a rectangular area.
class Position {
    private:
        /// @brief The maximum horizontal coordinate in pixels.
        const int boundX;
        /// @brief The maximum vertical coordinate in pixels.
        const int boundY;
        /// @brief The horizontal coordinate in pixels.
        int x;
        /// @brief The vertical coordinate in pixels.
        int y;

        /// @author Erin Kissick
        /// @brief Clamps and updates the horizontal coordinate.
        /// @param x New horizontal position in pixels.
        void setX(int x) {
            this->x = utils::clamp(x, 0, boundX);
        }
        /// @author Erin Kissick
        /// @brief Clamps and updates the vertical coordinate.
        /// @param y New vertical position in pixels.
        void setY(int y) {
            this->y = utils::clamp(y, 0, boundY);
        }

    protected: // means only child classes can access these
        /// @author Erin Kissick
        /// @brief Creates a position inside the supplied bounds.
        /// @param x Initial horizontal coordinate.
        /// @param y Initial vertical coordinate.
        /// @param boundX Maximum horizontal coordinate.
        /// @param boundY Maximum vertical coordinate.
        Position(int x, int y, int boundX, int boundY) : 
            boundX(boundX), 
            boundY(boundY), 
            x(utils::clamp(x, 0, boundX)),
            y(utils::clamp(y, 0, boundY)) {}

        /// @author Erin Kissick
        /// @brief Updates both coordinates within the current bounds.
        /// @param x New horizontal coordinate.
        /// @param y New vertical coordinate.
        void set(double x, double y) {
            this->setX(x);
            this->setY(y);
        }

    public:
        // const here allows the function to be called on const Position objects
        // const means you cant modify x or y in this function, if you tried it would throw an error

        /// @author Erin Kissick
        /// @return The horizontal pixel coordinate.
        double getXCoord() const {
            return x;
        }
        /// @author Erin Kissick
        /// @return The vertical pixel coordinate.
        double getYCoord() const {
            return y;
        }
};

class TilePos; // needs to be declared here so that ScreenPos can use it in its setFromTilePos function

/// @author Erin Kissick
/// @brief A pixel position relative to the top-left corner of the screen.
// I don't even think this is used anywhere I made it in the beginning in case we needed it
class ScreenPos : public Position { 
    private:
        static const int boundX = 320;
        static const int boundY = 240;
    public:
        /// @author Erin Kissick
        /// @brief Creates a screen position from pixel coordinates.
        /// @param x Horizontal screen coordinate.
        /// @param y Vertical screen coordinate.
        ScreenPos(int x, int y) : Position(x, y, boundX, boundY) {}

        // comments explaining this syntax are above TilePos's set
        /// @author Erin Kissick
        /// @brief Copies another screen position.
        /// @param pos Screen position to copy.
        void set(const ScreenPos& pos) {
            Position::set(pos.getXCoord(), pos.getYCoord());
        }
        
        /// @author Erin Kissick
        /// @brief Updates the screen position by adding the board offset to a tile position.
        /// @param pos Board-relative position to convert.
        void setFromTilePos(const TilePos& pos); 
        // cant define this here because it uses a TilePos function, and TilePos's functions are defined after ScreenPos 
        // it is defined after TilePos
};


/// @author Erin Kissick
/// @brief A pixel position relative to the top-left corner of the board.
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

        /// @author Erin Kissick
        /// @brief Creates a board-relative position within the board bounds.
        /// @param x Horizontal coordinate in board pixels.
        /// @param y Vertical coordinate in board pixels.
        TilePos(int x, int y) : Position(x, y, boundX, boundY) {}
    public:
        /// @author Erin Kissick
        /// @brief Converts tile indices to the center of that board tile.
        /// @param x Zero-based tile column.
        /// @param y Zero-based tile row.
        /// @return The tile center in board pixels.
        static TilePos fromBoard(int x, int y) { return TilePos(((x + 1) * tileWidth) - tileWidth / 2, (y + 1) * tileHeight - tileHeight / 2); }

        /// @author Erin Kissick
        /// @brief Creates a tile position from board-relative pixels.
        /// @param x Horizontal board coordinate.
        /// @param y Vertical board coordinate.
        /// @return The corresponding board position.
        static TilePos fromCoordinates(int x, int y) { return TilePos(x, y); }

        /// @author Erin Kissick
        /// @return The equivalent screen position after adding the board offset.
        ScreenPos toScreenPos() const {
            return ScreenPos(getXCoord() + boardOffsetX, getYCoord() + boardOffsetY);
        }
        
        // these have to divide by tileWidth and tileHeight, which are in pixels.
        /// @author Erin Kissick
        /// @return The zero-based row containing this board position.
        int getTileY() const {
            return getYCoord() / tileHeight;
        }
        /// @author Erin Kissick
        /// @return The zero-based column containing this board position.
        int getTileX() const {
            return getXCoord() / tileWidth;
        }

        // trying to avoid accidently using a screen pos as a tile pos, so this is the only way you can set a position
        // :: is the scope resolution operator, it allows you to access a member of a class or namespace
        // . is the member access operator, it allows you to access a member of an object, so its not used here
        // & gets the reference ot the object so a copy isnt made, which is more efficient
        // const here means that the function isnt allowed to modify the object it is called on, so you can call this function on a const object
        // since we are getting the refrence to save memory but we dont want to modify the original object, const is used

        /// @author Erin Kissick
        /// @brief Copies another position in board coordinates.
        /// @param pos Board position to copy.
        void setCoordinates(const TilePos& pos) {
            Position::set(pos.getXCoord(), pos.getYCoord());
        }
};

// here is the definition of the ScreenPos function that couldn't be defined earlier
inline void ScreenPos::setFromTilePos(const TilePos& pos) {
    set(pos.toScreenPos());
}
