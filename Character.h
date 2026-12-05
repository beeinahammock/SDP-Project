#pragma once
#include "FEHLCD.h"
#include "Utils.h"
#include "Position.h"
#include "Item.h"
#include "FEHImages.h"

class Character {
    private:
        FEHImage playerUp{"Images/playerUp.png"};
        FEHImage playerDown{"Images/playerDown.png"};
        FEHImage playerLeft{"Images/playerLeft.png"};
        FEHImage playerRight{"Images/playerRight.png"};
        FEHImage playerUpRight{"Images/playerUpRight.png"};
        FEHImage playerDownRight{"Images/playerDownRight.png"};
        FEHImage playerUpLeft{"Images/playerUpLeft.png"};
        FEHImage playerDownLeft{"Images/playerDownLeft.png"};
        
        int x = utils::boardWidthPixels;
        int y = utils::boardHeightPixels;

        const int size=24, speed= 3; // Speed in pixels
        const int mapLeft = utils::gameBoardOffsetX;
        const int mapTop = utils::gameBoardOffsetY;
        const int mapRight = utils::boardWidthPixels + utils::gameBoardOffsetX;
        const int mapBottom = utils::boardHeightPixels + utils::gameBoardOffsetY;
        const int UP=0, DOWN=1, LEFT=2, RIGHT=3, UPRIGHT=4, UPLEFT=5, DOWNRIGHT=6, DOWNLEFT=7;

    public:
        // Up, down, left, right are 0, 1, 2, 3 respectively
        int orientation = UP;

        /// @author Mack Mirosh
        /// @brief Updates the sprite based on the character's orientation
        /// @param dir The direction the character is facing
        void updateSprite(int dir) {
            if (dir == UP) {
                playerUp.Draw(x,y);
            } else if (dir == DOWN) {
                playerDown.Draw(x,y);
            } else if (dir == LEFT) {
                playerLeft.Draw(x,y);
            } else {
                playerRight.Draw(x,y);
            }
        }

        // This function is seperate from updateSprite to reduce the if statements checked
        void updateSpriteDiag(int dir) {
            if (dir == UPRIGHT) {
                playerUpRight.Draw(x,y);
            } else if (dir == DOWNRIGHT) {
                playerDownRight.Draw(x,y);
            } else if (dir == UPLEFT) {
                playerUpLeft.Draw(x,y);
            } else {
                playerDownLeft.Draw(x,y);
            }
        }

        Item heldItem = Item::NONE;

        /// @author Mack Mirosh
        /// @brief Constructor for the Character class
        Character() {
            playerUp.Draw(x,y);
        }

        /// @author Erin Kissick
        /// @brief Returns the position of the character in tile coordinates
        /// @return TilePos object representing the character's position in tile coordinates
        TilePos getPosition() const {
            return TilePos::fromCoordinates(
                x - mapLeft + size / 2,
                y - mapTop + size / 2
            );
        }

        /// @author Erin Kissick
        /// @brief Returns the item held by the character
        /// @return Item object representing the item held by the character
        Item getHeldItem() {
            return heldItem;
        }

        /// @author Mack Mirosh
        /// @return Returns the orientation of the character
        int getOrientation() {
            return orientation;
        }

        /// @author Mack Mirosh
        /// @brief Moves the character
        /// @param dx The change in x position
        /// @param dy The change in y position
        void move(int dx, int dy) {
            // Get new orientation based on what key pressed
            if (dy < 0) {
                orientation = UP;
            } else if (dy > 0) {
                orientation = DOWN;
            } else if (dx < 0) {
                orientation = LEFT;
            } else if (dx > 0) {
                orientation = RIGHT;
            }

            // Character's new position does not go outside the map
            // Later add to this for diagonal movement?
            int newX = utils::clamp(x + dx*speed, mapLeft, mapRight - size);
            int newY = utils::clamp(y + dy*speed, mapTop, mapBottom - size);

            //Update coordinates and draw new
            x = newX;
            y = newY;
            updateSprite(orientation);
        }

        /// @author Mack Mirosh
        /// @brief Moves the character diagonally
        void moveDiag(int dx, int dy) {
            if (dy < 0 && dx < 0) {
                orientation = UPLEFT;
            } else if (dy > 0 && dx < 0) {
                orientation = DOWNLEFT;
            } else if (dy < 0 && dx > 0) {
                orientation = UPRIGHT;
            } else if (dy > 0 && dx > 0) {
                orientation = DOWNRIGHT;
            }

            int newX = utils::clamp(x + dx*speed, mapLeft, mapRight - size);
            int newY = utils::clamp(y + dy*speed, mapTop, mapBottom - size);

            x = newX;
            y = newY;
            updateSpriteDiag(orientation);
        }

        /// @author Mack Mirosh
        /// @brief Controls movement logic and prevents illegal movement like left and right at the same time
        void checkForMovement(bool a, bool b, bool c, bool d, bool e, bool f, bool g, bool h) {
            // a = W, b = A, c = S, d = D, e = W&A, f = W&D, g = S&A, h = S&D
            if (e && !c && !d) {
                moveDiag(-1, -1);
            } else if (f && !b && !c) {
                moveDiag(1, -1);
            } else if (g && !a && !d) {
                moveDiag(-1, 1);
            } else if (h && !a && !b) {
                moveDiag(1, 1);
            }
            else if (a && !b && !c && !d) {
                move(0, -1);
            } else if (b && !a && !c && !d) {
                move(-1, 0);
            } else if (c && !a && !b && !d) {
                move(0, 1);
            } else if (d && !a && !b && !c) {
                move(1, 0);
            }
        }
};