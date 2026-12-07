#pragma once
#include "Utils.h"
#include "Position.h"
#include "Item.h"
#include "FEHImages.h"
#include <string>

/// @author Erin Kissick and Mack Mirosh
/// @brief Tracks the player's position, direction, held item, and sprites.
class Character {
    private:
        // The order of these matters to load all the sprites
        static const int UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3, UPRIGHT = 4, UPLEFT = 5;
        static const int DOWNRIGHT = 6, DOWNLEFT = 7, NUM_SPRITE_SETS = 11, NUM_DIRS = 8;
        FEHImage sprites[NUM_SPRITE_SETS][NUM_DIRS];
        
        // Player position when game starts
        int x = utils::gameBoardOffsetX + 218;
        int y = utils::boardHeightPixels;

        const int size=24, speed= 4; // Speed in pixels per frame
        const int mapLeft = utils::gameBoardOffsetX;
        const int movementLeft = mapLeft + utils::tileWidth;
        const int mapTop = utils::gameBoardOffsetY;
        const int mapRight = utils::boardWidthPixels + utils::gameBoardOffsetX;
        const int mapBottom = utils::boardHeightPixels + utils::gameBoardOffsetY;

    public:
        int orientation = UP;

        Item heldItem = Item::NONE;

        /// @author Mack Mirosh
        /// @brief Draws the sprite for the held item and given direction
        /// @param dir The direction the character is facing
        void updateSprite(int dir) {
            sprites[static_cast<int>(heldItem)][dir].Draw(x, y);
        }

        /// @author Mack Mirosh
        /// @brief Constructor for the Character class
        Character() {

            const char* setNames[NUM_SPRITE_SETS] = {"Player", "Kale", "Soybeans", "Potatoes",
                                         "Pumpkins", "Raspberries", "KaleSeeds", "SoybeansSeeds", 
                                         "PotatoesSeeds", "PumpkinsSeeds", "RaspberriesSeeds"};
            const char* dirNames[NUM_DIRS] = {"Up", "Down", "Left", "Right",
                                            "UpRight", "UpLeft", "DownRight", "DownLeft"};
            // Load all sprites
            for (int s = 0; s < NUM_SPRITE_SETS; s++) {
                for (int d = 0; d < NUM_DIRS; d++) {
                    std::string file = std::string("Images/") + setNames[s] + dirNames[d] + ".png";
                    sprites[s][d].Open(file.c_str());
                }
            }

            updateSprite(UP);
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

        /// @author Erin Kissick
        /// @return The current facing direction as a sprite index.
        int getOrientation() {
            return orientation;
        }

        /// @author Mack Mirosh
        /// @brief Moves the character
        /// @param dx The change in x position
        /// @param dy The change in y position
        /// @param dir The direction to face after moving.
        void move(int dx, int dy, int dir) {
            orientation = dir; // Necessary to set this instead of just updateSprite(dir)

            // Ensure character's new position does not go outside the map
            int newX = utils::clamp(x + dx*speed, movementLeft, mapRight - size);
            int newY = utils::clamp(y + dy*speed, mapTop, mapBottom - size);

            //Update coordinates and draw new sprite
            x = newX;
            y = newY;
            updateSprite(orientation);
        }

        /// @author Mack Mirosh
        /// @brief Controls movement logic and prevents illegal movement like left and right at the same time
        /// @param a Whether W is pressed.
        /// @param b Whether A is pressed.
        /// @param c Whether S is pressed.
        /// @param d Whether D is pressed.
        /// @param e Whether W and A are pressed together.
        /// @param f Whether W and D are pressed together.
        /// @param g Whether S and A are pressed together.
        /// @param h Whether S and D are pressed together.
        void checkForMovement(bool a, bool b, bool c, bool d, bool e, bool f, bool g, bool h) {
            // a = W, b = A, c = S, d = D, e = W&A, f = W&D, g = S&A, h = S&D
            if (e && !c && !d) {
                move(-1, -1, UPLEFT);
            } else if (f && !b && !c) {
                move(1, -1, UPRIGHT);
            } else if (g && !a && !d) {
                move(-1, 1, DOWNLEFT);
            } else if (h && !a && !b) {
                move(1, 1, DOWNRIGHT);
            }
            else if (a && !b && !c && !d) {
                move(0, -1, UP);
            } else if (b && !a && !c && !d) {
                move(-1, 0, LEFT);
            } else if (c && !a && !b && !d) {
                move(0, 1, DOWN);
            } else if (d && !a && !b && !c) {
                move(1, 0, RIGHT);
            } else { // For any illegal movement, print last sprite, preventing multiple sprites being drawn
                updateSprite(orientation);
            }
        }
};
