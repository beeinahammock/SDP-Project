#pragma once
#include "FEHLCD.h"
#include "Utils.h"
#include "Position.h"

class Character {
    private:
        TilePos position = TilePos::fromCoordinates(126, 70);

        // orientation of character
        // item held - plant or plant seeds

        // int x=126, y=70;
        const int size=28, speed= 5; // Speed in pixels per s
        // Edges of map
        const int mapLeft = 20;
        const int mapTop = 10;
        const int mapRight = 300;
        const int mapBottom = 178;

    public:
        Character() {
            LCD.SetFontColor(RED);
            LCD.FillRectangle(position.getXCoord(), position.getYCoord(), size, size);
        }

        TilePos getPosition() {
            return position;
        }

        // Returns true if the position has changed, false if not (to avoid updating the LCD unncessarily)
        bool move(int dx, int dy) {
            int x = position.getXCoord();
            int y = position.getYCoord();
            printf("Character position: (%d, %d)\n", x, y);
            // Character's new position does not go outside the map
            int newX = utils::clamp(x + dx*speed, mapLeft, mapRight - size);
            int newY = utils::clamp(y + dy*speed, mapTop, mapBottom - size);
            position.setCoordinates(TilePos::fromCoordinates(newX, newY));
            printf("Character new position: (%d, %d)\n", newX, newY);

            if ((newX == x) && (newY == y)) {
                return false;
            }

            //Erase old location
            LCD.SetFontColor(BLACK);
            LCD.FillRectangle(x, y, size, size);
            //Update coordinates and draw new
            x = newX;
            y = newY;
            LCD.SetFontColor(RED);
            LCD.FillRectangle(x, y, size, size);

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