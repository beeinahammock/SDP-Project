#pragma once
#include "FEHLCD.h"
#include "Utils.h"
#include "Position.h"
#include "FEHImages.h"

class Character {
    private:
        TilePos position = TilePos::fromCoordinates(126, 70);
        // These will need to be replaced to be 24x24 of course
        FEHImage playerUp{"playerUp.png"};
        FEHImage playerDown{"playerDown.png"};
        FEHImage playerLeft{"playerLeft.png"};
        FEHImage playerRight{"playerRight.png"};
        // item held - plant or plant seeds
        int x = position.getXCoord();
        int y = position.getYCoord();
        const int size=28, speed= 5; // Speed in pixels
        const int mapLeft = 20;
        const int mapTop = 10;
        const int mapRight = 300;
        const int mapBottom = 178;
        const int UP = 0, DOWN = 1, LEFT = 2, RIGHT = 3;
        int orientation = UP;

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

    public:
        Character() {
            playerUp.Draw(x,y);
        }

        TilePos getPosition() {
            return position;
        }

        // Returns true if the position has changed, false if not (to avoid updating the LCD unncessarily)
        bool move(int dx, int dy) {
            // Get new orientation based on what key pressed
            int oldOrientation = orientation;
            if (dy < 0) {
                orientation = UP;
            } else if (dy > 0) {
                orientation = DOWN;
            } else if (dx < 0) {
                orientation = LEFT;
            } else if (dx > 0) {
                orientation = RIGHT;
            }

            printf("Character position: (%d, %d)\n", x, y);
            // Character's new position does not go outside the map
            int newX = utils::clamp(x + dx*speed, mapLeft, mapRight - size);
            int newY = utils::clamp(y + dy*speed, mapTop, mapBottom - size);
            position.setCoordinates(TilePos::fromCoordinates(newX, newY));
            printf("Character new position: (%d, %d)\n", newX, newY);

            // Does not update LCD if nothing needs to change
            if ((newX == x) && (newY == y) && (orientation == oldOrientation)) {
                return false;
            }

            //Erase old location
            LCD.SetFontColor(BLACK);
            LCD.FillRectangle(x, y, size, size);
            //Update coordinates and draw new
            x = newX;
            y = newY;
            updateSprite(orientation);

            return true;
        }
};

enum class Item {
    KALE,
    SOYBEANS,
    POTATOES,
    PUMPKINS,
    RASPBERRIES,

    KALE_SEEDS,
    SOYBEAN_SEEDS,
    POTATO_SEEDS,
    PUMPKIN_SEEDS,
    RASPBERRY_SEEDS,
};